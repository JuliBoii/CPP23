module;

#include <fmt/format.h>
#include <filesystem>
#include <memory>
#include <vector>

export module utilities;

import custom_types;
import Boxes;

export auto public_access_example() -> void {
    custom_types_struct::Pixel p1{};
    custom_types_class::Pixel_P p2{};

    p1.m_color = 0xFFA01C00;
    p2.x_position = 41;
    p2.y_position = 3;
    p1.x_position = 784;

    fmt::println("Struct Pixel Color: {:#010x}", p1.m_color);
    fmt::println("Struct Pixel Position: ({}, {})\n", p1.x_position, p1.y_position);

    fmt::println("Class Pixel Color: {:#010x}", p2.m_color);
    fmt::println("Class Pixel Position: ({}, {})\n", p2.x_position, p2.y_position);
}

export auto private_access_example() -> void {
    [[maybe_unused]] custom_types_struct::Pixel_P p1{};
    [[maybe_unused]] custom_types_class::Pixel p2{};

    fmt::println("Cannot access p1 nor p2");
}

export auto setter_and_getters_example() -> void {
    custom_types_class::Pixel p;

    fmt::println("Pixel on the Stack:");
    fmt::println("Modifying Private Variables\n");
    p.set_color(0xff81ca00);
    p.set_x_position(412);
    p.set_y_position(500);

    // Stack
    fmt::println("Accessing Private Variables");
    fmt::println("Get Pixel Color: {:#010x}", p.get_color());
    fmt::println("Get Pixel Position: ({}, {})\n", p.get_x_position(), p.get_y_position());

    // Using Raw Pointers
    fmt::println("Pixel on the Heap:");
    const auto *p2 = new custom_types_class::Pixel(0xaa1c3f00, 300, 400);
    fmt::println("Get Pixel Color: {:#010x}", p2->get_color());
    fmt::println("Get Pixel Position: ({}, {})\n", p2->get_x_position(), p2->get_y_position());
    delete p2;

    // Using Unique Pointers
    const auto p3 = std::make_unique<custom_types_class::Pixel>(0x1c8a0000, 50, 480);
    fmt::println("Get Pixel Color: {:#010x}", p3->get_color());
    fmt::println("Get Pixel Position: ({}, {})\n", p3->get_x_position(), p3->get_y_position());

    auto copy_p = p;
    fmt::println("Get Pixel Color: {:#010x}", copy_p.get_color());
    fmt::println("Get Pixel Position: ({}, {})\n", p.get_x_position(), copy_p.get_y_position());
}

export auto fib = [](this auto self, int n) -> int {
    return n <= 1 ? n : self(n - 1) + self(n - 2);
};

export auto constructor_delegation_example() -> void {
    [[maybe_unused]] delegation_class::Pixel p{}; // Uses default constructor
    [[maybe_unused]] delegation_class::Pixel p1{0xFFFF0000}; // Use Color-only Constructor
    [[maybe_unused]] delegation_class::Pixel p2{0xFFAABB00, 100, 40}; // Directly Use three-argument Constructor
    [[maybe_unused]] delegation_class::Pixel p3{p2}; // Use Copy Constructor
}

export auto explicit_conversion_example() -> void {
    std::uint32_t color{0xFFC1AB00};
    fmt::println("\nExplict Conversion Example");
    // If the One-Argument Constructor is explicit, this will not compile
    delegation_class::print_pixel(color);
    // explicit_constructor::print_pixel(color); // Uncomment to see the difference
}

export auto assignment_demo() -> void {
    fmt::println("\nAssignment demo");
    custom_types_class::Pixel p{0xFFFFFF00, 0, 0}; // Three-Argument Constructor
    [[maybe_unused]] custom_types_class::Pixel p1{p}; // Copy Constructor
    custom_types_class::Pixel p2{}; // Default Constructor
    p2 = p; // Assignment
    custom_types_class::Pixel p3 = p2; // Copy Constructor
}

export auto copy_assignment_demo() -> void {
    fmt::println("\nCopy Assignment Demo");
    copy_operator_example::Pixel p1{0xFFFF0000, 100, 50};
    copy_operator_example::Pixel p2{0xFFFF00FF, 499, 31};

    p2 = p1;

    fmt::println("\nPixel 1 color: {:#010x}", p1.get_color());
    fmt::println("Pixel 1 Position: ({}, {})", p1.get_x(), p1.get_y());
    fmt::println("Pixel 1 Position (Smart): ({}, {})\n", p1.get_smart_x(), p1.get_smart_y());

    fmt::println("Pixel 2 color: {:#010x}", p2.get_color());
    fmt::println("Pixel 2 Position: ({}, {})", p2.get_x(), p2.get_y());
    fmt::println("Pixel 2 Position (Smart): ({}, {})\n", p2.get_smart_x(), p2.get_smart_y());
}

export auto distinguish_copy_constructor_and_assignment_demo() -> void {
    fmt::println("\nDistinguishing Between Copy Constructor and Copy Assignment");
    copy_operator_example::Pixel p3{0xFFAA1C00, 41, 841};
    copy_operator_example::Pixel p4{p3}; // Copy Constructor

    p4 = p3; // Assignment Operator
}

export auto pod_type_io_demo() -> void {
    namespace fs = std::filesystem;
    fs::path file_path = pod_types::get_path();
    file_path /= "sample_pod_file.bin";

    pod_types::PODType pod = {34, 3.14159};

    // Write pod object to file
    if (pod_types::write_pod(file_path, pod)) {
        fmt::println("\nWrote to file: {}", file_path.string());
    } else {
        fmt::println("\nFailed to write to file: {}", file_path.string());
    }

    pod_types::PODType read_pod;
    if (pod_types::read_pod(file_path, read_pod)) {
        fmt::println("\nRead from file: {}", file_path.string());
        fmt::println("read_pod:\n\tid = {}\n\tvalue = {}", read_pod.id, read_pod.value);
    } else {
        fmt::println("\nFailed to read from file: {}", file_path.string());
    }
}

export auto vector_pod_io_demo() -> void {
    fmt::println("\nVector PODType I/O");
    namespace fs = std::filesystem;
    fs::path file_path = pod_types::get_path();
    file_path /= "sample_vec_pod_file.bin";

    std::vector<pod_types::PODType> pod_vec{
        {.id = 1, .value = 1.1},
        {.id = 2, .value = 10.5},
        {.id = 3, .value = 85},
        {.id = 4, .value = 78456},
        {.id = 5, .value = 4.96845}
    };

    // Writing vector to file
    if (pod_types::vector_pod_write(file_path, pod_vec)) {
        fmt::println("\nWritten to file: {}", file_path.string());
    } else {
        fmt::println("\nFailed to write to file: {}", file_path.string());
    }

    // Reading file and pushing information to existing vector
    std::vector<pod_types::PODType> read_pod;
    if (pod_types::vector_pod_read(file_path, read_pod)) {
        fmt::println("\nRead from file: {}", file_path.string());

        for (const auto &[pod_id, pod_value]: read_pod) {
            fmt::println("\tid = {}\n\tvalue = {}", pod_id, pod_value);
        }
    } else {
        fmt::println("\nFailed to read from file: {}", file_path.string());
    }
}

export auto non_pod_type_io_demo() -> void {
    fmt::println("\nNon-POD type I/O:");
    namespace fs = std::filesystem;

    std::vector<non_pod_types::Person> persons{
        {.name = "Alice", .age = 40},
        {.name = "Bob", .age = 61},
        {.name = "Tanaka", .age = 23},
        {.name = "Juan", .age = 21}
    };

    fs::path file_path = pod_types::get_path();
    file_path /= "sample_non_pod_file.bin";

    non_pod_types::write_persons_to_file(persons, file_path);

    std::vector<non_pod_types::Person> loaded_persons = non_pod_types::read_persons_from_file(file_path);

    fmt::println("Printing loaded People Data:");
    for (const auto &person: loaded_persons) {
        fmt::println("\nPerson: {}", person.name);
        fmt::println("Age: {}", person.age);
    }
}

export auto friend_demo() -> void {
    fmt::println("\nFriend demo:");
    friend_examples::Pixel p1{0xFF00FF00, 100, 50};
    friend_examples::Pixel p2{0xFF00FF00, 200, 560};

    friend_examples::Canvas canvas;

    canvas.display_pixel(p1);
    canvas.display_pixel(p2);

    friend_examples::print_pixel(p1);
    friend_examples::print_pixel(p2);

    canvas.modify_pixel(p1, 0xFFFFFF00, 0, 731);
    canvas.display_pixel(p1);
    friend_examples::print_pixel(p1);
}
