#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;
struct ProbTableRow {
    int time;
    double prob;
    double cum_prob;
    int range_low;
    int range_high;
};
std::string minsToClock(int total_minutes) {
    int hour = 07 + (total_minutes / 60); // 7:00 pm is hour 07
    int min = total_minutes % 60;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hour
        << ":" << std::setfill('0') << std::setw(2) << min;
    return oss.str();
}
vector<ProbTableRow> build_table(vector<int> times, vector<double> probs, int range_scale) {
    vector<ProbTableRow> table;
    double cum = 0;
    int previous_high = 0;
    for (size_t i = 0; i < times.size(); ++i) {
        cum += probs[i];
        int low = previous_high + 1;
        int high = int(cum * range_scale + 0.5);
        table.push_back({ times[i], probs[i], cum, low, high });
        previous_high = high;
    }
    return table;
}
vector<int> LCG(int a, int b, int m, int seed, int n, int range_scale) {
    vector<int> rnums;
    int xn = seed;
    for (int i = 0; i < n; ++i) {
        xn = (a * xn + b) % m;
        rnums.push_back((xn * range_scale) / m + 1); // Map to 1 - range_scale
    }
    return rnums;
}
int get_time_from_rnum(const vector<ProbTableRow>& table, int rnum) {
    for (const auto& row : table) {
        if (rnum >= row.range_low && rnum <= row.range_high)
            return row.time;
    }
    return table.back().time; // fallback
}

int main() {
    vector<int> inter_times = { 2, 3, 4, 5, 6 };
    vector<double> inter_probs = { 0.15, 0.25, 0.20, 0.25, 0.15 };
    vector<int> serv_times = { 2, 3, 4, 5, 6 };
    vector<double> serv_probs = { 0.10, 0.25, 0.30, 0.20, 0.15 };

    int scale = 100; // random numbers from 1 to 100

    auto inter_table = build_table(inter_times, inter_probs, scale);
    auto serv_table = build_table(serv_times, serv_probs, scale);

    cout << "Interarrival Time Table" << endl;
    cout << setw(6) << "Time" << setw(12) << "Prob" << setw(18) << "Cum. Prob" << setw(8) << "Range" << endl;
    for (const auto& row : inter_table)
        cout << setw(6) << row.time << setw(12) << row.prob << setw(18) << row.cum_prob
        << setw(8) << row.range_low << "-" << row.range_high << endl;

    cout << "\nService Time Table" << endl;
    cout << setw(6) << "Time" << setw(12) << "Prob" << setw(18) << "Cum. Prob" << setw(8) << "Range" << endl;
    for (const auto& row : serv_table)
        cout << setw(6) << row.time << setw(12) << row.prob << setw(18) << row.cum_prob
        << setw(8) << row.range_low << "-" << row.range_high << endl;

    vector<int> rand_arrival = LCG(23, 7, 101, 42, 50, scale);
    vector<int> rand_serv = LCG(43, 19, 127, 13, 50, scale);

    cout << "\nSimulation Table\n";
    cout << left
        << setw(5) << "Car"
        << setw(8) << "Rnd.Arr"
        << setw(8) << "Int.Arr"
        << setw(11) << "Arr.Time"
        << setw(11) << "Srv.Start"
        << setw(8) << "Rnd.Srv"
        << setw(9) << "Srv.Time"
        << setw(9) << "Srv.End"
        << setw(11) << "Wait.Cust"
        << setw(11) << "Wait.Serv"
        << endl;

    int arrival_time = 0;
    int service_start = 0;
    int service_end = 0;
    for (int i = 0; i < 50; ++i) {
        int inter = i == 0 ? 0 : get_time_from_rnum(inter_table, rand_arrival[i]);
        arrival_time = (i == 0) ? 0 : (arrival_time + inter); // first is 0 min
        int serv = get_time_from_rnum(serv_table, rand_serv[i]);
        service_start = max(service_end, arrival_time);
        service_end = service_start + serv;
        int wait_cust = max(0, service_start - arrival_time);
        int wait_serv = max(0, arrival_time - service_end);

        cout << i + 1 << "\t" << rand_arrival[i] << "\t" << inter << "\t"
            << minsToClock(arrival_time) << "\t\t" << minsToClock(service_start)
            << rand_serv[i] << "\t" << serv << "\t\t" << service_end
            << "\t" << wait_cust << "\t\t" << wait_serv << endl;
    }
    return 0;
}