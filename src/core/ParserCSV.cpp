#include "core/ParserCSV.h"
#include "core/Exception.h"

#include <cstddef>
#include <cstdio>
#include <fstream>

inline std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }

    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }

    return s.substr(start, end - start);
}


Row::Row() = default;
Row::Row(std::vector<std::string> values, const std::unordered_map<std::string, std::size_t>* header_idx) : _values(std::move(values)), _header_idx(header_idx) {}

const std::string& Row::operator[](std::size_t i) const {
    return _values.at(i);
}

const std::string& Row::at(std::size_t i) const {
    return _values.at(i);
}

const std::string& Row::at(const std::string& column) const {
    if (!_header_idx) {
        throw ParsingException("No header index in the file");
    }

    auto it = _header_idx->find(column);
    if (it == _header_idx->end()) {
        throw ParsingException("Unknown column: " + column);
    }

    return _values.at(it->second);
}

bool Row::has(const std::string& column) const {
    return _header_idx && _header_idx->find(column) != _header_idx->end();
}

std::size_t Row::size() const {
    return _values.size();
}

const std::vector<std::string>& Row::values() const {
    return _values;
}

std::ostream& operator<<(std::ostream& os, const Row& row) {
    for (std::size_t i = 0; i < row.size(); ++i) {
        os << row.at(i);
        if (i != row.size() - 1) os << ',';
    }

    return os;
}



Table::Table() = default;

const std::vector<std::string>& Table::headers() const {
    return _headers;
}

const std::vector<Row>& Table::rows() const {
    return _rows;
}

std::size_t Table::row_count() const {
    return _rows.size();
}

std::size_t Table::column_count() const {
    return _headers.size();
}

bool Table::has_column(const std::string& name) const {
    return _header_idx.find(name) != _header_idx.end();
}

std::size_t Table::column_index(const std::string& name) const {
    auto it = _header_idx.find(name);
    if (it == _header_idx.end()) {
        throw ParsingException("Unknown column: " + name);
    }

    return it->second;
}



void Parser::build_header_index(Table& table) {
    table._header_idx.clear();

    for (std::size_t i = 0; i < table._headers.size(); ++i) {
        table._header_idx[table._headers[i]] = i;
    }
}

bool Parser::is_empty(const std::vector<std::string>& fields) {
    for (const auto& f : fields) {
        for (char c : f) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }
    
    return true;
}

void Parser::parse_file(const std::string& path, Table& table, bool has_header) {
    std::ifstream in(path);
    if (!in.is_open()) {
        throw ParsingException{"Cannot open file: " + path};
    }

    std::string line;
    bool first_line = true;

    while (std::getline(in, line)) {
        std::vector<std::string> fields;
        parse_line(line, fields);

        if (first_line && has_header) {
            if (fields.empty()) {
                throw ParsingException{"Empty header."};
            }

            table._headers = std::move(fields);
            build_header_index(table);
            first_line = false;
            continue;
        }

        first_line = false;

        if (is_empty(fields)) {
            continue;
        }

        if (has_header && fields.size() < table._headers.size()) {
            fields.resize(table._headers.size());
        }

        table._rows.emplace_back(std::move(fields), &table._header_idx);
    }

    if (has_header && table._headers.empty()) {
        throw ParsingException{"File has no header."};
    }
}

void Parser::parse_line(const std::string& line, std::vector<std::string>& result) {
    std::string current;
    bool in_quotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];

        if (c == '"') {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
                current.push_back('"');
                ++i;
            }
            
            else {
                in_quotes = !in_quotes;
            }
        }
        
        else if (c == ',' && !in_quotes) {
            result.push_back(trim(current));
            current.clear();
        }
        
        else {
            current.push_back(c);
        }
    }

    result.push_back(trim(current));
}