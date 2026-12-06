module;

export module parser;

import std;
import reflect;

export namespace parser
{
using Fields = std::map<std::string_view, std::string_view>;

struct ParseObject {
    std::string_view name{};
    Fields fields{};
};

void strip_space(std::string_view data, std::size_t& i) {
    while (i < data.size() &&
           std::isspace(static_cast<unsigned char>(data[i]))) {
        ++i;
    }
}

ParseObject parse_object(std::string_view data, std::size_t& i) {
    ParseObject object;

    strip_space(data, i);

    if (i >= data.size() || data[i] != '[') {
        throw std::runtime_error("Expected '['");
    }

    ++i;

    std::size_t s = i;

    while (i < data.size() && data[i] != ']') {
        ++i;
    }

    if (i >= data.size()) {
        throw std::runtime_error("Expected ']'");
    }

    object.name = data.substr(s, i - s);
    ++i;

    while (i < data.size()) {
        strip_space(data, i);

        if (i >= data.size() || data[i] == '[') {
            break;
        }

        s = i;

        while (i < data.size() &&
               !std::isspace(static_cast<unsigned char>(data[i])) &&
               data[i] != '=') {
            ++i;
        }

        if (s == i) {
            throw std::runtime_error("Expected key");
        }

        auto key = data.substr(s, i - s);

        strip_space(data, i);

        if (i >= data.size() || data[i] != '=') {
            throw std::runtime_error("Expected '='");
        }

        ++i;
        strip_space(data, i);

        s = i;

        while (i < data.size() &&
               data[i] != '\n' &&
               data[i] != '\r') {
            ++i;
        }

        auto value = data.substr(s, i - s);

        while (!value.empty() &&
               std::isspace(static_cast<unsigned char>(value.back()))) {
            value.remove_suffix(1);
        }

        if (!object.fields.emplace(key, value).second) {
            throw std::runtime_error("Duplicate field");
        }
    }

    return object;
}

std::vector<ParseObject> parse(std::string_view data) {
    std::vector<ParseObject> objects;

    std::size_t i = 0;

    while (i < data.size()) {
        strip_space(data, i);

        if (i >= data.size()) {
            break;
        }

        objects.push_back(parse_object(data, i));
    }

    return objects;
}

template <typename T>
std::vector<T> get_objects(std::string_view data) {
    static auto parse_objects = parse(data);

    const std::string type_name = reflect::type_to_string<T>();

    std::vector<T> objects;

    for (const auto& parsed : parse_objects) {
        if (parsed.name != type_name) {
            continue;
        }

        objects.push_back(
            reflect::construct<T>(parsed.fields)
        );
    }

    return objects;
}

}
