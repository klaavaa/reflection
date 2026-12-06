module;

export module reflect;

import std;

export namespace reflect
{

template <typename T>
void dump(const T& obj) {
    constexpr auto ctx = std::meta::access_context::unchecked();
    static constexpr auto members = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx));
    std::println("{}", std::meta::display_string_of(^^T));
    template for (constexpr auto m : members) {
        std::println("  {} = {}", std::meta::identifier_of(m), obj.[: m :]);
        
    }
}

template <typename T>
T convert_string_to_value(std::string_view value) {
    if constexpr (std::is_same_v<T, std::string>) return std::string(value);
    else if constexpr (std::is_same_v<T, bool>) return value == "true";
    else if constexpr (std::is_arithmetic_v<T>) {
        T result{};

        auto [ptr, ec] = std::from_chars(
                value.data(),
                value.data() + value.size(),
                result
        );

        if (ec != std::errc{} || ptr != value.data() + value.size()) {
            throw std::invalid_argument("Invalid value");
        }
        return result;
    }
    else {
        static_assert(false, "Unsupported conversion type");
    }
}

template <typename T>
T construct(const std::map<std::string_view, std::string_view>& key_value_pairs) {

    T obj;
    constexpr auto ctx = std::meta::access_context::unchecked();
    template for (constexpr auto m : std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) {
        constexpr auto name = std::meta::identifier_of(m);
        using type = [:std::meta::type_of(m):];
        
        
        if (key_value_pairs.contains(name)) {
            obj.[:m:] = convert_string_to_value<type>(key_value_pairs.at(name));
        }
    }


    return obj;

}

template <typename T>
consteval auto type_to_string() {
    constexpr auto ctx = std::meta::access_context::unchecked();
    return std::define_static_string(
        std::meta::identifier_of(^^T)
    );
}

consteval auto string_to_meta_type(std::string_view name) {
    
    constexpr auto ctx = std::meta::access_context::unchecked();
    
    template for (constexpr auto m : std::define_static_array(std::meta::members_of(^^::, ctx))) {
        if constexpr (std::meta::is_type(m)) {
            if (std::meta::identifier_of(m) == name) {
                return m;
            }
        }
    }

    return std::meta::info{};

}




}
