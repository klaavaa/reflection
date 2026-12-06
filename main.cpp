import reflect;
import parser;
import std;

struct Vec2 {
    float x;
    float y;
};

struct Entity {
    std::string name;
    std::size_t id;
    bool is_alive;
};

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

    auto objs2 = parser::get_objects<Entity>(sv);
    for (const auto& obj : objs2) {
        reflect::dump(obj);
    }

    return 0;
}
