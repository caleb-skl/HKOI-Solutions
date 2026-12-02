// M2102 Social Distancing and miamia
// Parse the chart with line feeds ignored.  Every note is
// terminated by a comma: "T," is a single note, "[...],"
// a multiple note, and a comma on its own is a rest.  A
// note lasts 240/(B*V) seconds with the B and V in force
// at that point; "(B)" and "{V}" change them; "&R" sets
// the base length.  Total = R + sum of note durations.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string rest((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    string s;
    for (char ch : rest)
        if (ch != '\n' && ch != '\r' && ch != ' ' && ch != '\t') s.push_back(ch);
    long double base = 0, total = 0;
    long double B = 120, V = 4;
    size_t i = 0, n = s.size();
    auto parseInt = [&]() -> long long {
        long long v = 0;
        while (i < n && isdigit((unsigned char)s[i])) { v = v * 10 + (s[i] - '0'); i++; }
        return v;
    };
    while (i < n) {
        char ch = s[i];
        if (ch == '&') {
            i++;
            size_t start = i;
            while (i < n && (isdigit((unsigned char)s[i]) || s[i] == '.')) i++;
            base = strtod(s.substr(start, i - start).c_str(), nullptr);
        } else if (ch == '(') {
            i++;
            B = (long double)parseInt();
            if (i < n && s[i] == ')') i++;
        } else if (ch == '{') {
            i++;
            V = (long double)parseInt();
            if (i < n && s[i] == '}') i++;
        } else if (ch == '[') {
            while (i < n && s[i] != ']') i++;
            if (i < n) i++; // past ']'
            total += 240.0L / (B * V);
            if (i < n && s[i] == ',') i++; // the note's terminating comma
        } else if (isdigit((unsigned char)ch)) {
            i++; // the pitch digit
            total += 240.0L / (B * V);
            if (i < n && s[i] == ',') i++; // terminating comma
        } else if (ch == ',') {
            i++; // rest note
            total += 240.0L / (B * V);
        } else {
            i++;
        }
    }
    long double ans = base + total;
    cout << fixed << setprecision(6) << (double)ans << "\n";
    return 0;
}
