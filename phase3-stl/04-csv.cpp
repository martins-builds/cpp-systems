#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <exception>
#include <map>
#include <chrono>
#include <utility>

class ScopedTimer {
public:
    explicit ScopedTimer(std::string label)
        : label_(std::move(label)), start_(std::chrono::steady_clock::now()) {}
    ~ScopedTimer() {
        auto end = std::chrono::steady_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start_).count();
        std::cout << label_ << ": " << us / 1000.0 << " ms\n";
    }
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;
private:
    std::string label_;
    std::chrono::steady_clock::time_point start_;
};

struct Stats {
    int min = 0, max = 0;
    long sum = 0;
    int n = 0;
};

struct Sample {
    unsigned int t;
    short ax, ay, az, gx, gy, gz;
};

void add(Stats& s, int v) {
    if (s.n == 0) s.min = s.max = v;
    if (v < s.min) s.min = v;
    if (v > s.max) s.max = v;
    s.sum += v;
    s.n++;
}

std::vector<Sample> load_csv(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        std::cerr << "error: cannot open " << path << "\n";
        return {};
    }

    std::vector<Sample> out;
    int skipped = 0;
    std::string line;
    std::getline(in, line);                          // skip the header
    bool first = true;

    while (std::getline(in, line)) {
        if (first) std::cout << "Size without \\r strip: " << line.size() << "\n";
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (first) {
            std::cout << "Size with \\r strip: " << line.size() << "\n";
            first = false;
        }
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string field;
        std::vector<int> v;
        try {                                          
            while (std::getline(ss, field, ',')) v.push_back(std::stoi(field));
        } catch (const std::exception&) {              
            skipped++;                                 
            continue;                                  
        }

        if (v.size() != 7) {
            skipped++;
            continue;
        }
        out.push_back({static_cast<unsigned int>(v[0]),
                       static_cast<short>(v[1]), static_cast<short>(v[2]),
                       static_cast<short>(v[3]), static_cast<short>(v[4]),
                       static_cast<short>(v[5]), static_cast<short>(v[6])});
    }
    if (skipped > 0)                                   
        std::cerr << "skipped " << skipped << " bad lines\n";
    return out;
}

int main(int argc, char** argv) {
    std::map<std::string, Stats> stats;
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <recording.csv>\n";
        return 1;
    }
        std::vector<Sample> data;
    {
        ScopedTimer t("load_csv");
        data = load_csv(argv[1]);
    }

    if (data.empty()) {
        std::cerr << "no samples\n";
        return 1;
    }
    std::cout << "samples: " << data.size() << "\n";
    std::cout << "first t=" << data.front().t << " last t=" << data.back().t << "\n";
    
    for (const auto& s : data) {
        add(stats["ax"], s.ax);
        add(stats["ay"], s.ay);
        add(stats["az"], s.az);
        add(stats["gx"], s.gx);
        add(stats["gy"], s.gy);
        add(stats["gz"], s.gz);
    }
    for (const auto& [name, st] : stats)
        std::cout << name << " min " << st.min << " max " << st.max
                << " mean " << static_cast<double>(st.sum) / st.n << "\n";
    return 0;
}