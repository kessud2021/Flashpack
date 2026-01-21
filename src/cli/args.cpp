#include "args.h"
#include <algorithm>

namespace flashpack {

void Arguments::parse(int argc, char* argv[]) {
    if (argc < 2) {
        return;
    }

    command_ = argv[1];

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg.substr(0, 2) == "--") {
            std::string flag = arg.substr(2);
            size_t eq_pos = flag.find('=');

            if (eq_pos != std::string::npos) {
                std::string key = flag.substr(0, eq_pos);
                std::string value = flag.substr(eq_pos + 1);
                flags_[key] = value;
            } else {
                if (i + 1 < argc && argv[i + 1][0] != '-') {
                    flags_[flag] = argv[i + 1];
                    ++i;
                } else {
                    flags_[flag] = "true";
                }
            }
        } else if (arg[0] == '-') {
            std::string flag = arg.substr(1);
            flags_[flag] = "true";
        } else {
            positional_.push_back(arg);
        }
    }
}

std::string Arguments::command() const {
    return command_;
}

std::optional<std::string> Arguments::get(const std::string& flag) const {
    auto it = flags_.find(flag);
    if (it != flags_.end()) {
        return it->second;
    }
    return std::nullopt;
}

bool Arguments::has(const std::string& flag) const {
    return flags_.count(flag) > 0;
}

std::vector<std::string> Arguments::positional() const {
    return positional_;
}

}
