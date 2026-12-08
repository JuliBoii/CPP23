module;

#include <cstdint>
#include <cstring>
#include <memory>
#include <utility>
#include <fmt/format.h>
#include <filesystem>
#include <fstream>
#include <vector>

export module custom_types;

namespace custom_types_struct {
    export struct Pixel {
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};
    };

    export struct Pixel_P {
    private:
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};
    };
}

namespace custom_types_class {
    export class Pixel_P {
    public:
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};
    };

    export class Pixel {
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};

    public:
        // Default Constructor
        Pixel() = default;

        // Constructors
        // Pixel(const std::uint32_t color, const unsigned int x, const unsigned int y) {
        //     m_color = color;
        //     x_position = x;
        //     y_position = y;
        // }

        // Constructor List Initialization
        Pixel(const std::uint32_t m_color, const unsigned int x_position,
              const unsigned int y_position) : m_color{m_color}, x_position{x_position}, y_position{y_position} {
            fmt::println("Pixel Created!");
        }

        // Copy Constructor
        Pixel(const Pixel &object) : m_color{object.m_color}, x_position{object.x_position},
                                     y_position{object.y_position} {
            fmt::println("Pixel Copied!");
        }

        // Destructor
        ~Pixel() {
            fmt::println("~Pixel()");
        }

        Pixel &operator=(const Pixel &other) {
            if (this == &other) {
                return *this; // handle self-assignment
            }

            // Copy
            this->m_color = other.m_color;
            this->x_position = other.x_position;
            this->y_position = other.y_position;

            fmt::println("Pixel copy-assigned");

            return *this;
        }

        // Setters
        auto set_color(this Pixel &self, const std::uint32_t &m_color) -> void {
            self.m_color = m_color;
        }

        auto set_x_position(const unsigned int &new_x_position) -> void {
            this->x_position = new_x_position;
        }

        auto set_y_position(const unsigned int &new_y_position) -> void {
            this->y_position = new_y_position;
        }

        // Getters
        [[nodiscard]] auto get_color() const -> std::uint32_t {
            return this->m_color;
        }

        [[nodiscard]] auto get_x_position() const -> unsigned int {
            return this->x_position;
        }

        [[nodiscard]] auto get_y_position() const -> unsigned int {
            return this->y_position;
        }
    };
}

namespace delegation_class {
    export class Pixel {
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};

    public:
        // Default Constructor
        Pixel() = default;

        // Constructor with color only, delegates to the three-argument constructor
        Pixel(const std::uint32_t m_color) : Pixel(m_color, 0, 0) {
            fmt::println("Color only constructor!");
        }

        // The constructor below is not valid, since delegating call must be the only item in the member initializer list
        /*
        Pixel(const std::uint32_t m_color) : Pixel(m_color, 0, 0), x_position{9} {
            fmt::println("Color only constructor!");
        }
        */

        // Constructor List Initialization
        // Will be doing the heavy lifting for other constructors
        Pixel(const std::uint32_t m_color, const unsigned int x_position,
              const unsigned int y_position) : m_color{m_color}, x_position{x_position}, y_position{y_position} {
            fmt::println("Three-argument Constructor!");
        }

        // Copy Constructor
        Pixel(const Pixel &object) : Pixel(object.m_color, object.x_position, object.y_position) {
            fmt::println("Copy Constructor");
        }

        // Destructor
        ~Pixel() {
            fmt::println("~Pixel()");
        }

        // Getters
        [[nodiscard]] auto get_color() const -> std::uint32_t {
            return m_color;
        }

        [[nodiscard]] auto get_x_position() const -> unsigned int {
            return x_position;
        }

        [[nodiscard]] auto get_y_position() const -> unsigned int {
            return y_position;
        }
    };

    export auto print_pixel(const Pixel &object) -> void {
        fmt::println("Pixel:");
        fmt::println("\tcolor = {:08X}", object.get_color());
        fmt::println("\tX Position: {}", object.get_x_position());
        fmt::println("\tY Position: {}\n", object.get_y_position());
    }
}

namespace explicit_constructor {
    export class Pixel {
        std::uint32_t m_color{0xFF000000};
        unsigned int x_position{0};
        unsigned int y_position{0};

    public:
        Pixel() = default;

        // Constructor with only one argument
        // explicit is used to prevent implicit conversions
        explicit Pixel(const std::uint32_t m_color) : Pixel(m_color, 0, 0) {
            fmt::println("Color only constructor!");
        }

        Pixel(const std::uint32_t m_color, const unsigned int x_position,
              const unsigned int y_position) : m_color{m_color}, x_position{x_position}, y_position{y_position} {
            fmt::println("Three-argument Constructor!");
        }

        Pixel(const Pixel &object) : Pixel(object.m_color, object.x_position, object.y_position) {
            fmt::println("Copy Constructor");
        }

        ~Pixel() {
            fmt::println("~Pixel()");
        }

        // Getters
        [[nodiscard]] auto get_color() const -> std::uint32_t {
            return m_color;
        }

        [[nodiscard]] auto get_x_position() const -> unsigned int {
            return x_position;
        }

        [[nodiscard]] auto get_y_position() const -> unsigned int {
            return y_position;
        }
    };

    export auto print_pixel(const Pixel &object) -> void {
        fmt::println("Pixel:");
        fmt::println("\tcolor = {:08X}", object.get_color());
        fmt::println("\tX Position: {}", object.get_x_position());
        fmt::println("\tY Position: {}\n", object.get_y_position());
    }
}

namespace copy_operator_example {
    export struct Position {
        unsigned int x_position{0};
        unsigned int y_position{0};
    };

    export class Pixel {
        std::uint32_t m_color{0xFF000000};
        Position *m_pos{nullptr};
        std::unique_ptr<Position> m_smart_pos;

    public:
        Pixel() = default;

        Pixel(const uint32_t color, const unsigned int x, const unsigned int y) : m_color{color},
            m_pos{new Position{x, y}},
            m_smart_pos{
                std::make_unique<Position>(Position{x, y})
            } {
            fmt::println("Three-argument Constructor!");
        }

        // Copy constructor for deep copy
        Pixel(const Pixel &other) : m_color{other.m_color}, m_pos{new Position{*other.m_pos}},
                                    m_smart_pos{std::make_unique<Position>(*other.m_smart_pos)} {
            fmt::println("Copy Constructor");
        }

        /*//Copy assignment operator
        Pixel &operator=(const Pixel &source) {
            //Self assignment check
            if (this == &source) {
                return *this;
            }

            //Copy the color
            m_color = source.m_color;

            //Deep copies
            if (m_pos != nullptr) {
                delete m_pos; // Clean the old memory
            }
            m_pos = new Position{*source.m_pos};

            //Do the same for the smart pointer
            m_smart_pos = std::make_unique<Position>(*source.m_smart_pos);

            fmt::println("Pixel copy-assigned (with both raw and smart pointers)");

            return *this;
        }*/
        void swap(Pixel &other) noexcept {
            std::swap(m_color, other.m_color);
            std::swap(m_pos, other.m_pos);
            std::swap(m_smart_pos, other.m_smart_pos);
        }

        Pixel &operator=(const Pixel &other) {
            Pixel temp(other); // Creates a temporary Object
            swap(temp); // swap contents
            fmt::println("Pixel operator=()");
            return *this;
        }

        ~Pixel() {
            delete m_pos;
            fmt::println("~Pixel()");
        }

        // Getters and setters for color
        [[nodiscard]] uint32_t get_color() const {
            return m_color;
        }

        void set_color(const uint32_t color) {
            this->m_color = color;
        }

        // Getters and setters for raw pointer (m_pos)
        [[nodiscard]] unsigned int get_x() const {
            return this->m_pos->x_position;
        }

        [[nodiscard]] unsigned int get_y() const {
            return this->m_pos->y_position;
        }

        void set_x(const unsigned int x) const {
            this->m_pos->x_position = x;
        }

        void set_y(const unsigned int y) const {
            this->m_pos->y_position = y;
        }

        // Getters and setters for smart pointer (m_smart_pos)
        [[nodiscard]] unsigned int get_smart_x() const {
            return this->m_smart_pos->x_position;
        }

        [[nodiscard]] unsigned int get_smart_y() const {
            return this->m_smart_pos->y_position;
        }

        void set_smart_x(const unsigned int x) const {
            this->m_smart_pos->x_position = x;
        }

        void set_smart_y(const unsigned int y) const {
            this->m_smart_pos->y_position = y;
        }
    };

    // global swap function
    export void swap(Pixel &first, Pixel &second) noexcept {
        first.swap(second);
    }
}


namespace pod_types {
    export auto get_path() -> std::filesystem::path {
        namespace fs = std::filesystem;
        fs::path filepath = [] -> fs::path {
            fs::path execution_path{fs::current_path()};
            fs::path temp_path{};

            for (auto directory = execution_path.begin(); *directory != "cmake-build"; ++directory) {
                temp_path /= *directory;
            }
            return temp_path;
        }();

        return filepath;
    }

    export struct PODType {
        int id;
        double value;
    };

    export auto write_pod(const std::filesystem::path &filename, const PODType &pod) -> bool {
        std::ofstream out_file(filename, std::ios::binary);

        if (!out_file) {
            fmt::println("Failed to open file: {}", filename.string());
            return false;
        }

        out_file.write(reinterpret_cast<const char *>(&pod), sizeof(PODType));
        return out_file.good();
    }

    export auto read_pod(const std::filesystem::path &filename, PODType &pod) -> bool {
        std::ifstream in_file(filename, std::ios::binary);

        if (!in_file) {
            fmt::println("Failed to open file: {}", filename.string());
            return false;
        }

        in_file.read(reinterpret_cast<char *>(&pod), sizeof(PODType));
        return in_file.good();
    }

    export auto vector_pod_write(const std::filesystem::path &filename, const std::vector<PODType> &pod_vec) -> bool {
        std::ofstream out_file(filename, std::ios::binary);

        if (!out_file) {
            fmt::println("\nFailed to open file: {}", filename.string());
            return false;
        }

        for (const auto &pod: pod_vec) {
            out_file.write(reinterpret_cast<const char *>(&pod), sizeof(PODType));
        }

        if (!out_file.good()) {
            fmt::println("\nFailed to write to file: {}", filename.string());
            return false;
        }

        out_file.close();
        return true;
    }

    export auto vector_pod_read(const std::filesystem::path &filename, std::vector<PODType> &pod_vec) -> bool {
        std::ifstream in_file(filename, std::ios::binary);

        if (!in_file) {
            fmt::println("Failed to open file: {}", filename.string());
            return false;
        }

        PODType read_pod;

        while (in_file.read(reinterpret_cast<char *>(&read_pod), sizeof(PODType))) {
            pod_vec.push_back(read_pod);
        }

        if (!in_file.eof() && !in_file.good()) {
            fmt::println("\nFailed to read file: {}", filename.string());
            return false;
        }

        in_file.close();
        return true;
    }
}

namespace non_pod_types {
    export class Person {
    public:
        std::string name;
        int age;

        auto serialization(std::ofstream &ofs) const -> void {
            std::size_t name_size = name.size();
            ofs.write(reinterpret_cast<const char *>(&name_size), sizeof(name_size));
            ofs.write(name.data(), name_size);
            ofs.write(reinterpret_cast<const char *>(&age), sizeof(age));
        }

        auto deserialization(std::ifstream &ifs) -> void {
            std::size_t name_size;

            ifs.read(reinterpret_cast<char *>(&name_size), sizeof(name_size));

            name.resize(name_size);

            // Read the name and age from file and store in the object's member data
            ifs.read(name.data(), name_size);
            ifs.read(reinterpret_cast<char *>(&age), sizeof(age));
        }
    };

    export auto write_persons_to_file(const std::vector<Person> &person_vec,
                                      const std::filesystem::path &path) -> void {
        std::ofstream ofs(path, std::ios::binary);

        if (!ofs) {
            fmt::println("Failed to open file for writing: {}\n", path.string());
            return;
        }

        size_t vector_size = person_vec.size();
        ofs.write(reinterpret_cast<const char *>(&vector_size), sizeof(vector_size));

        for (const auto &p: person_vec) {
            p.serialization(ofs);
        }

        fmt::println("Serialized {} person(s) to file: {}\n", vector_size, path.string());
    }

    export auto read_persons_from_file(const std::filesystem::path &path) -> std::vector<Person> {
        std::ifstream ifs(path, std::ios::binary);

        if (!ifs) {
            fmt::println("Failed to open file for reading: {}\n", path.string());
            return {};
        }

        size_t vector_size;
        ifs.read(reinterpret_cast<char *>(&vector_size), sizeof(vector_size));

        std::vector<Person> persons(vector_size);
        for (auto &p: persons) {
            p.deserialization(ifs);
        }

        fmt::println("Deserialized {} person(s) from file: {}\n", vector_size, path.string());
        return persons;
    }
}

namespace friend_examples {
    export class Pixel {
        std::uint32_t m_color{0xFF000000};
        unsigned int m_pos_x{0};
        unsigned int m_pos_y{0};

        friend class Canvas;

        friend auto print_pixel(const Pixel &p) -> void;

    public:
        Pixel() = default;

        // Constructor with only one argument
        // explicit is used to prevent implicit conversions
        explicit Pixel(const std::uint32_t m_color) : Pixel(m_color, 0, 0) {
            fmt::println("Color only constructor!");
        }

        Pixel(const std::uint32_t m_color, const unsigned int x_position,
              const unsigned int y_position) : m_color{m_color}, m_pos_x{x_position}, m_pos_y{y_position} {
            fmt::println("Three-argument Constructor!");
        }

        Pixel(const Pixel &object) : Pixel(object.m_color, object.m_pos_x, object.m_pos_y) {
            fmt::println("Copy Constructor");
        }

        ~Pixel() {
            fmt::println("~Pixel()");
        }

        // Getters
        [[nodiscard]] auto get_color() const -> std::uint32_t {
            return m_color;
        }

        [[nodiscard]] auto get_x_position() const -> unsigned int {
            return m_pos_x;
        }

        [[nodiscard]] auto get_y_position() const -> unsigned int {
            return m_pos_y;
        }
    };

    export class Canvas {
    public:
        static void modify_pixel(Pixel &p, const std::uint32_t new_color, const unsigned int new_x,
                                 const unsigned int new_y) {
            // Directly access private members of Pixel
            p.m_color = new_color;
            p.m_pos_x = new_x;
            p.m_pos_y = new_y;
        }

        static void display_pixel(const Pixel &p) {
            fmt::println("Canvas displaying Pixel:\n\tcolor = 0x{:08X}\n\tposition = ({}, {})",
                         p.m_color,
                         p.m_pos_x,
                         p.m_pos_y);
        }
    };

    export auto print_pixel(const Pixel &p) -> void {
        fmt::println("Pixel:\n\tcolor = 0x{:08X}\n\tposition = ({}, {})",
                     p.m_color,
                     p.m_pos_x,
                     p.m_pos_y);
    }
}
