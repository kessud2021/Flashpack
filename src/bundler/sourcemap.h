#pragma once

#include <string>
#include <vector>
#include <unordered_map>

namespace flashpack {

struct SourceMapping {
    int generated_line;
    int generated_column;
    int source_index;
    int source_line;
    int source_column;
    int name_index;
};

class SourceMap {
public:
    SourceMap();

    void add_source(const std::string& source_path);
    void add_name(const std::string& name);
    void add_mapping(int gen_line, int gen_col, int src_idx, int src_line, int src_col,
                    int name_idx = -1);

    std::string generate_json();

private:
    std::vector<std::string> sources_;
    std::vector<std::string> names_;
    std::vector<SourceMapping> mappings_;
    std::unordered_map<std::string, int> source_index_;
    std::unordered_map<std::string, int> name_index_;

    std::string encode_vlq(int value);
    std::string generate_mappings_string();
};

}
