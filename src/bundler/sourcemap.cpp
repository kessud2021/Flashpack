#include "sourcemap.h"
#include <sstream>
#include <algorithm>

namespace flashpack {

SourceMap::SourceMap() {}

void SourceMap::add_source(const std::string& source_path) {
    if (source_index_.find(source_path) == source_index_.end()) {
        source_index_[source_path] = sources_.size();
        sources_.push_back(source_path);
    }
}

void SourceMap::add_name(const std::string& name) {
    if (name_index_.find(name) == name_index_.end()) {
        name_index_[name] = names_.size();
        names_.push_back(name);
    }
}

void SourceMap::add_mapping(int gen_line, int gen_col, int src_idx, int src_line,
                            int src_col, int name_idx) {
    SourceMapping mapping = {gen_line, gen_col, src_idx, src_line, src_col, name_idx};
    mappings_.push_back(mapping);
}

std::string SourceMap::encode_vlq(int value) {
    value = value < 0 ? (-value << 1) | 1 : (value << 1);

    std::string result;
    do {
        int digit = value & 0x1f;
        value >>= 5;
        if (value > 0) {
            digit |= 0x20;
        }
        result += "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/="[digit];
    } while (value > 0);

    return result;
}

std::string SourceMap::generate_mappings_string() {
    std::string mappings;

    std::sort(mappings_.begin(), mappings_.end(),
              [](const SourceMapping& a, const SourceMapping& b) {
                  if (a.generated_line != b.generated_line) {
                      return a.generated_line < b.generated_line;
                  }
                  return a.generated_column < b.generated_column;
              });

    int prev_gen_col = 0;
    int prev_src_idx = 0;
    int prev_src_line = 0;
    int prev_src_col = 0;
    int prev_name_idx = 0;
    int prev_gen_line = 0;

    for (const auto& mapping : mappings_) {
        if (mapping.generated_line > prev_gen_line) {
            for (int i = 0; i < mapping.generated_line - prev_gen_line; ++i) {
                mappings += ';';
            }
            prev_gen_col = 0;
            prev_gen_line = mapping.generated_line;
        } else if (prev_gen_line != 0) {
            mappings += ',';
        }

        mappings += encode_vlq(mapping.generated_column - prev_gen_col);
        prev_gen_col = mapping.generated_column;

        if (mapping.source_index >= 0) {
            mappings += encode_vlq(mapping.source_index - prev_src_idx);
            prev_src_idx = mapping.source_index;

            mappings += encode_vlq(mapping.source_line - prev_src_line);
            prev_src_line = mapping.source_line;

            mappings += encode_vlq(mapping.source_column - prev_src_col);
            prev_src_col = mapping.source_column;

            if (mapping.name_index >= 0) {
                mappings += encode_vlq(mapping.name_index - prev_name_idx);
                prev_name_idx = mapping.name_index;
            }
        }
    }

    return mappings;
}

std::string SourceMap::generate_json() {
    std::ostringstream json;

    json << "{";
    json << "\"version\":3,";

    json << "\"sources\":[";
    for (size_t i = 0; i < sources_.size(); ++i) {
        if (i > 0) json << ",";
        json << "\"" << sources_[i] << "\"";
    }
    json << "],";

    json << "\"names\":[";
    for (size_t i = 0; i < names_.size(); ++i) {
        if (i > 0) json << ",";
        json << "\"" << names_[i] << "\"";
    }
    json << "],";

    json << "\"mappings\":\"" << generate_mappings_string() << "\",";
    json << "\"file\":\"bundle.js\"";

    json << "}";

    return json.str();
}

}
