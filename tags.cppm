module;

export module tags;

import std;

export namespace tags {

struct test_tag {};

constexpr test_tag test;


struct on_update_tag  {};
struct on_init_tag    {};
struct on_destroy_tag {};

constexpr on_update_tag  on_update;
constexpr on_init_tag    on_init;
constexpr on_destroy_tag on_destroy;

template <typename T, typename F>
consteval auto functions_with_tag() {
    constexpr auto ctx = std::meta::access_context::unchecked();
    std::vector<F> result; 
    template for (constexpr auto m : std::define_static_array(std::meta::members_of(^^::, ctx))) {
        if constexpr (std::meta::is_function(m) &&
                !std::meta::annotations_of_with_type(m, ^^T).empty()) {
            result.push_back(&[:m:]);
        } 
    }
    return std::define_static_array(result);
}

struct print_tag {};
constexpr print_tag print;


struct random {
    float low;
    float high;
};


template <class Class, typename Tag>
consteval auto members_with_tag() {
    constexpr auto ctx = std::meta::access_context::unchecked();
    std::vector<std::meta::info> meta;

    template for (constexpr auto m : std::define_static_array(std::meta::nonstatic_data_members_of(^^Class, ctx))) {
        if (std::meta::annotations_of_with_type(m, ^^Tag).size() > 0) {
            meta.push_back(m);
        }

    }
    return std::define_static_array(meta);
}

struct RandomInfo {
    std::meta::info m;
    random r;
};

template <typename T>
consteval auto members_to_randomize() {
    constexpr auto ctx = std::meta::access_context::unchecked();
    std::vector<RandomInfo> meta;

    template for (constexpr auto m : std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) {
        constexpr auto annotations = std::define_static_array(std::meta::annotations_of_with_type(m, ^^random));
        if (annotations.size() > 0) {
            random r = std::meta::extract<random>(annotations[0]);
            meta.emplace_back(m, r);
        }


    }
    return std::define_static_array(meta);
}

template <typename T>
consteval auto things_to_print() {
    return members_with_tag<T, print_tag>();
}


template <typename T>
void print_obj(const T& obj) {
    
    static constexpr auto meta_info = things_to_print<T>();

    std::println("{}", std::meta::display_string_of(^^T));
    template for (constexpr auto m : meta_info) {
        std::println("  {} = {}", std::meta::identifier_of(m), obj.[: m :]);
    }
}

float random_float(float low, float high) {
    static std::random_device rd;
    static std::mt19937 e2(rd());
    std::uniform_real_distribution<> d(low, high);
    return d(e2);
}

template <typename T>
void randomize_fields(T& obj) {
    constexpr auto ctx = std::meta::access_context::unchecked();

    template for (constexpr auto m : std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) {
        constexpr auto annotations = std::define_static_array(std::meta::annotations_of_with_type(m, ^^random));
        if constexpr (annotations.size() > 0) {
            random r = std::meta::extract<random>(annotations[0]);
            obj.[:m:] = random_float(r.low, r.high);
        }
    }
}








}
