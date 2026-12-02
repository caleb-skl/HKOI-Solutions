#include <bits/stdc++.h>
using namespace std;

// PC2312: classify each birthday by the statement's
// ranges and print the counts in the statement's order.
// Convert (month, day) to an ordinal with February given
// 29 days (Feb 29 is a valid input); each sign starts on
// a fixed date, Capricorn (from Dec 22) wraps the year,
// so dates before Jan 20 are Capricorn.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> months = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    vector<int> mdays = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    vector<int> monthStart(13, 0);
    monthStart[1] = 0;
    for (int i = 2; i <= 12; i++) monthStart[i] = monthStart[i - 1] + mdays[i - 2];
    auto ordinal = [&](int month, int day) { return monthStart[month] + day; };
    struct Sign { string name; int startOrd; };
    // starts in calendar order within the year
    vector<Sign> byStart = {
        {"Aquarius", ordinal(1, 20)},
        {"Pisces", ordinal(2, 19)},
        {"Aries", ordinal(3, 21)},
        {"Taurus", ordinal(4, 20)},
        {"Gemini", ordinal(5, 21)},
        {"Cancer", ordinal(6, 22)},
        {"Leo", ordinal(7, 23)},
        {"Virgo", ordinal(8, 23)},
        {"Libra", ordinal(9, 23)},
        {"Scorpio", ordinal(10, 24)},
        {"Sagittarius", ordinal(11, 22)},
        {"Capricorn", ordinal(12, 22)},
    };
    map<string, long long> cnt;
    vector<string> order = {"Aries","Taurus","Gemini","Cancer","Leo","Virgo","Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces"};
    for (auto& s : order) cnt[s] = 0;
    for (int i = 0; i < N; i++) {
        string ms;
        int day;
        cin >> ms >> day;
        int month = 0;
        for (int j = 0; j < 12; j++) if (months[j] == ms) month = j + 1;
        int ord = ordinal(month, day);
        string sign = "Capricorn";  // before Jan 20, or from Dec 22
        for (auto& s : byStart) {
            if (ord >= s.startOrd) sign = s.name;
            else break;
        }
        cnt[sign]++;
    }
    for (auto& s : order) cout << s << ": " << cnt[s] << "\n";
    return 0;
}
