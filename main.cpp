import reflect;
import parser;
import tags;
import std;

struct Vec2 {
    [[=tags::print]]
    [[=tags::random{0.0, 1.0}]]
    float x;
    [[=tags::print]]
    [[=tags::random{0.0, 1.0}]]
    float y;
};

struct Entity {
    [[=tags::print]]
    std::string  name;

    std::size_t id;

    [[=tags::print]] 
    bool is_alive;
};



[[=tags::on_update]]
void update(float dt) {
    std::println("updating {}", dt);
}
[[=tags::on_update]]
void update2(float dt) {
    std::println("updating2");
}

[[=tags::on_init]]
void init() {
    std::println("initializing");
}
[[=tags::on_init]]
void init2() {
    std::println("initializing2");
}

[[=tags::on_destroy]]
void destroy() {
    std::println("destroying");
}
[[=tags::on_destroy]]
void destroy2() {
    std::println("destroying2");
}



int main()
{
    constexpr char data[] = {
#embed "test"
    };

    std::string_view sv{data, sizeof(data)};
    std::vector<Vec2> objs = parser::get_objects<Vec2>(sv);

    for (const auto& obj : objs) {
        reflect::dump(obj);
    }


    const auto call = [](const auto& f_ptr, auto&&... args) { f_ptr(std::forward<decltype(args)>(args)...); };

    auto ifs = tags::functions_with_tag<tags::on_init_tag, void(*)()>();
    std::for_each(ifs.begin(), ifs.end(), call);

    auto ufs = tags::functions_with_tag<tags::on_update_tag, __typeof__(&update)>();

    for (std::size_t i = 0; i < 5; i++) {
        std::for_each(ufs.begin(), ufs.end(), [&](const auto& f) {
                call(f, (float)i);
        });
    }
    
    auto dfs = tags::functions_with_tag<tags::on_destroy_tag, void(*)()>();
    std::for_each(dfs.begin(), dfs.end(), call);

    Entity e;
    e.name = "asd";
    e.id = 12;

    tags::print_obj(e);
    Vec2 v;
    tags::randomize_fields(v);
    tags::print_obj(v);

    return 0;
}
