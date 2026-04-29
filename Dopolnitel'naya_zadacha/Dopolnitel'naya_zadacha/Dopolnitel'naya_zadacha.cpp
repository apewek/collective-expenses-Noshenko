#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

const double EPS = 1e-9;

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

vector<string> split(const string& s, char delim) {
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while (getline(ss, item, delim)) {
        string trimmed = trim(item);
        if (!trimmed.empty()) tokens.push_back(trimmed);
    }
    return tokens;
}

int main() {
    ifstream in("input.txt");
    ofstream out("output.txt");
    if (!in.is_open() || !out.is_open()) {
        cerr << "Error opening files." << endl;
        return 1;
    }

    string firstLine;
    getline(in, firstLine);
    stringstream ss(firstLine);
    int N;
    ss >> N;
    vector<string> names(N);
    map<string, int> nameToIdx;
    for (int i = 0; i < N; ++i) {
        ss >> names[i];
        nameToIdx[names[i]] = i;
    }

    vector<double> spent(N, 0.0);
    vector<double> liability(N, 0.0);

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        size_t slashPos = line.find('/');
        string leftPart, rightPart;
        if (slashPos != string::npos) {
            leftPart = trim(line.substr(0, slashPos));
            rightPart = trim(line.substr(slashPos + 1));
        }
        else {
            leftPart = trim(line);
            rightPart = "";
        }

        stringstream leftStream(leftPart);
        string spenderName;
        double amount;
        leftStream >> spenderName >> amount;
        if (spenderName.empty()) continue;

        int spenderIdx = nameToIdx[spenderName];
        spent[spenderIdx] += amount;

        set<int> excluded;
        if (!rightPart.empty()) {
            vector<string> exclNames = split(rightPart, ',');
            for (const string& en : exclNames) {
                if (nameToIdx.find(en) != nameToIdx.end())
                    excluded.insert(nameToIdx[en]);
            }
        }

        int includedCount = N - excluded.size();
        double share = amount / includedCount;

        for (int i = 0; i < N; ++i) {
            if (excluded.find(i) == excluded.end()) {
                liability[i] += share;
            }
        }
    }

    out << fixed << setprecision(1);
    for (int i = 0; i < N; ++i) {
        out << names[i] << " " << spent[i] << " " << liability[i] << "\n";
    }

    vector<double> net(N);
    for (int i = 0; i < N; ++i) {
        net[i] = spent[i] - liability[i];
    }

    vector<pair<double, int>> payers;
    vector<pair<double, int>> receivers;
    for (int i = 0; i < N; ++i) {
        if (net[i] < -EPS) payers.push_back({ -net[i], i });
        else if (net[i] > EPS) receivers.push_back({ net[i], i });
    }

    sort(payers.begin(), payers.end(), greater<pair<double, int>>());
    sort(receivers.begin(), receivers.end(), greater<pair<double, int>>());

    size_t i = 0, j = 0;
    while (i < payers.size() && j < receivers.size()) {
        double transfer = min(payers[i].first, receivers[j].first);
        if (transfer > EPS) {
            out << names[payers[i].second] << " " << transfer << " " << names[receivers[j].second] << "\n";
        }
        payers[i].first -= transfer;
        receivers[j].first -= transfer;
        if (payers[i].first < EPS) i++;
        if (receivers[j].first < EPS) j++;
    }

    return 0;
}