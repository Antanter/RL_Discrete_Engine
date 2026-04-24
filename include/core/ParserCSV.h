#ifndef PARSERCSV_H
#define PARSERCSV_H

#include <string>
#include <unordered_map>
#include <vector>

/// @brief Saves the information about a row in a CSV file. Optionally contains a pointer to the header index, which is by default a nullptr.
class Row {
    private:
    std::vector<std::string> _values;
    const std::unordered_map<std::string, std::size_t>* _header_idx = nullptr;

    public:
    Row();
    Row(std::vector<std::string> values, const std::unordered_map<std::string, std::size_t>* header_index);

    /// @param i Index of the column.
    const std::string& operator[](std::size_t i) const;
    /// @param i Index of the column.
    const std::string& at(std::size_t i) const;
    /// @param column Name of the the column in header.
    const std::string& at(const std::string& column) const;

    /// @param column Name of the the column in header.
    bool has(const std::string& column) const;

    std::size_t size() const;
    const std::vector<std::string>& values() const;
};


/// @brief Saves the information about the whole CSV file.
class Table {
    private:
    friend class Parser;
    std::vector<std::string> _headers;
    std::unordered_map<std::string, std::size_t> _header_idx;
    std::vector<Row> _rows;

    public:
    Table();

    const std::vector<std::string>& headers() const;
    const std::vector<Row>& rows() const;

    std::size_t row_count() const;
    std::size_t column_count() const;

    bool has_column(const std::string& name) const;
    std::size_t column_index(const std::string& name) const;
};

/// @brief Parses the CSV file.
class Parser {
    private:
    /// @brief Builds a header index out of headers.
    /// @param table Table to build the index.
    static void build_header_index(Table& table);

    /// @brief Checks whether headers are empty.
    /// @param fields Index of the column.
    static bool is_empty(const std::vector<std::string>& fields);

    public:
    /// @param path Path of the file to parse.
    /// @param table Table to which parse the file.
    /// @param has_header Specifies if file has a header.
    static void parse_file(const std::string& path, Table& table, bool has_header = true);

    /// @param line Parses a line.
    /// @param result The vector to which result of parse is written.
    static void parse_line(const std::string& line, std::vector<std::string>& result);
};

#endif