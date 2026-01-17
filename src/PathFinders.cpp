#include <unistd.h>
#include <limits.h>
#include <stdexcept>
#include "PathFinders.hpp"


std::string get_exe_path() {
    char buf[PATH_MAX];
    ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (len <= 0) throw std::runtime_error("readlink(/proc/self/exe) failed");
    buf[len] = '\0';
    return std::string(buf);
}

std::string dirname_of(const std::string& path) {
    std::size_t pos = path.find_last_of('/');
    if (pos == std::string::npos) throw std::runtime_error("Cannot get dirname");
    if (pos == 0) return "/";
    return path.substr(0, pos);
}

std::string join_path(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (a.back() == '/') return a + b;
    return a + "/" + b;
}

std::string parent_n(const std::string& path, int n) {
    std::string cur = path;
    for (int i = 0; i < n; ++i) {
        cur = dirname_of(cur);
    }
    return cur;
}