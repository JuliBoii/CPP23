module;

#include <cstdint>
#include <memory>
#include <utility>
#include <fmt/format.h>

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
    export void swap(Pixel &first, Pixel &second) {
        first.swap(second);
    }
}
