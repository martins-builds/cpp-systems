#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Sample { unsigned int t; short ax, ay, az; };

class Tracer {
public:
    explicit Tracer(std::string name) : name_(std::move(name)) {
        std::cout << "acquire " << name_ << "\n";
    }
    ~Tracer() { std::cout << "release " << name_ << "\n"; }
    Tracer(const Tracer&) = delete;
    Tracer& operator=(const Tracer&) = delete;
private:
    std::string name_;
};

void early_exit(bool fail) {
    Tracer a("a");
    if (fail) return;                 // a is still released
    Tracer b("b");
    std::cout << "work done\n";
}

void newFunc(bool fail){
    Tracer* t = new Tracer("raw");
    if (fail) return; 
    delete t;
}
int main() {
    early_exit(true);
    early_exit(false);

    auto p = std::make_unique<Sample>(Sample{0, 120, 0, 980});
    std::cout << "p->ax " << p->ax << "\n";

    auto q = std::move(p);            // ownership moves
    std::cout << "p is " << (p ? "set" : "null") << "\n";
    std::cout << "q->ax " << q->ax << "\n";

        auto s1 = std::make_shared<Tracer>("shared");
    auto s2 = s1;
    auto s3 = s1;
    std::cout << "count " << s1.use_count() << "\n";

    s1.reset();
    std::cout << "after reset: s1 " << s1.use_count()
              << " s2 " << s2.use_count()
              << " s3 " << s3.use_count() << "\n";
    
    newFunc(true);
    newFunc(false);

    return 0;
}