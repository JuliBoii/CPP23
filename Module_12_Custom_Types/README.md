# Custom Types

Custom types are a mechanism that allows one to build a C++ type (built from fundamental C++ data types). The core
concept will be the `class` keyword, which we use to set up these custom data types.

<!--@formatter:off-->
<!-- TOC -->
* [Custom Types](#custom-types)
  * [Creating a `class`](#creating-a-class)
    * [Member Functions to access `private` variables](#member-functions-to-access-private-variables)
    * [Constructors](#constructors)
      * [Constructor Initializer Lists (Inside `class` definition)](#constructor-initializer-lists-inside-class-definition)
        * [Why should it be used?](#why-should-it-be-used)
      * [Copy Constructors](#copy-constructors)
        * [Shallow Copy v.s. Deep Copy](#shallow-copy-vs-deep-copy)
        * [Best Practice](#best-practice)
    * [Destructors](#destructors)
    * [Copy Assignment Operator (`=`)](#copy-assignment-operator-)
      * [Working with Pointers](#working-with-pointers)
      * [Copy-And-Swap Idiom](#copy-and-swap-idiom)
  * [Constructor & Compiler Behavior](#constructor--compiler-behavior)
    * [No Constructors Defined](#no-constructors-defined)
    * [Only a Default Constructor Defined](#only-a-default-constructor-defined)
    * [Only a Copy Constructor](#only-a-copy-constructor)
    * [Have a Single/Multi-Argument (Non-copy) Constructor](#have-a-singlemulti-argument-non-copy-constructor)
    * [Have a Default & Single/Multi-Argument Constructor](#have-a-default--singlemulti-argument-constructor)
  * [Constructor Delegation](#constructor-delegation)
    * [How does it work?](#how-does-it-work)
    * [Execution Order & Lifetime](#execution-order--lifetime)
    * [Syntax Rules](#syntax-rules)
  * [Explicit Constructors](#explicit-constructors)
    * [Why use the `explicit` keyword?](#why-use-the-explicit-keyword)
    * [Modern C++ Nuances](#modern-c-nuances)
  * [Explicit Object Parameters (C++23)](#explicit-object-parameters-c23)
    * [Recursive Lambda's](#recursive-lambdas)
    * [Rules and Restrictions](#rules-and-restrictions)
  * [Writing and Reading Objects](#writing-and-reading-objects)
    * [POD and Non-POD Types](#pod-and-non-pod-types)
      * [Example of I/O for PODs](#example-of-io-for-pods)
      * [Example I/O for Non-POD Types](#example-io-for-non-pod-types)
<!-- TOC -->
<!--@formatter:on-->

## Creating a `class`

For this example, we will be making a pixel type. The type is called `Pixel`.

```c++
namespace custom_type_struct {
    struct Pixel {
        // A struct defaults to public members
        uint32_t m_color{0xFF000000};
        unsigned int pos_x{0};
        unsigned int pos_y{0};
    };
}
```

> Note: We use `struct` rather than the `class` keyword here.
> A `struct` and `class` are functionally identical, but differ in how their default access specifiers and default
> inheritance behaviors. Additionally, `struct`'s cannot be used as type parameter keywords for templates—A topic
> soon to be covered—, while `class` can.

In the `Pixel` body, we specify what is making up the pixel data type. In this case, a `Pixel` is defined by three
pieces of information:

- The Color of the pixel
  - A 32-bit integer
  - A hex value containing:
    - The red value
    - The green value
    - The blue value
    - Transparency/Alpha value
- The Position of the `Pixel`
  - Both being `unsigned int`
    - An x-axis position (increasing from left to right)
    - A y-axis position (increasing from top to bottom)
    - We will not support negative value positions, in this example

As we stated in our note, a `struct` defaults has a different, default, access specifier to a `class`. A `struct`
defaults to having a `public` access specifier. This `public` keyword controls the visibility and accessibility of
class members—variables and functions.

This keyword, along with `private`, form the backbone of encapsulation by separating an object's interface from its
internal implementation.

So, a `public` access specifier allows access from anywhere in the program where the object is visible. While a
`private` access specifier allows accessibility **only** within the class itself. Thus, a `class` will default to a
`private` access specifier. This does not mean we cannot change the respective behaviors, we just have to use the
respective keyword in the body of the `struct`/`class`. Thus, changing the accessibility behavior of anything
following the declaration of the keyword.

For example, the same `Pixel` type can be made using `class` but we need to use the `public` keyword, in order to
achieve the same behavior as the `struct` example.

```c++
namespace custom_type_class {
    class Pixel {
        public:
            uint32_t m_color{0xFF000000};
            unsigned int pos_x{0};
            unsigned int pos_y{0};
    };
}
```

Any variable/member function declared prior to the `public` keyword, would have a `private` accessibility behavior.

This results in the ability to do the following:

```c++
#include <fmt/format.h>

auto main() -> int {
    custom_types_struct::Pixel p1{};
    custom_types_class::Pixel p2{};

    fmt::println("Struct Pixel Color: {:#010x}", p1.m_color);
    fmt::println("Struct Pixel Position: ({}, {})\n", p1.x_position, p1.y_position);

    fmt::println("Class Pixel Color: {:#010x}", p2.m_color);
    fmt::println("Class Pixel Position: ({}, {})", p2.x_position, p2.y_position);
    return 0;
}
```

In both cases we are able to access the data variables that make up the `Pixel` object. The `public` allows one to
access variables/functions within the object without any abstraction. Meaning, we are able to directly access the
varaibles/functions.

Otherwise, especially with default `class`, the accessibility of variables/functions would not straight forward.
Thus, with `private` variables/functions we need setters/getters to access the members. That is if we even want such
variables/functions to be accessed. Which coincides with the topics of Abstraction and Encapsulation.

But an example will be showcased below:

```c++
namespace custom_type_struct {
    ...
    struct Pixel_P {
        private:
          uint32_t m_color{0xFF000000};
          unsigned int pos_x{0};
          unsigned int pos_y{0};
    };
}

namespace custom_type_class {
    ...
    class Pixel_P {
        uint32_t m_color{0xFF000000};
        unsigned int pos_x{0};
        unsigned int pos_y{0};
    };
}
```

Using the same example, replacing `Pixel` with `Pixel_P`:

```c++
auto main() -> int {
    custom_types_struct::Pixel_P p1{};
    custom_types_class::Pixel_P p2{};

    fmt::println("Struct Pixel Color: {:#010x}", p1.m_color);
    fmt::println("Struct Pixel Position: ({}, {})\n", p1.x_position, p1.y_position);

    fmt::println("Class Pixel Color: {:#010x}", p2.m_color);
    fmt::println("Class Pixel Position: ({}, {})", p2.x_position, p2.y_position);
    return 0;
}
```

We get the following output when trying to compile the program:

```terminaloutput
/tmp/Module_12_Custom_Types/utilities.ixx:24:53: error: 'm_color' is a private member of 'custom_types_struct::Pixel_P'
   24 |     fmt::println("Struct Pixel Color: {:#010x}", p1.m_color);
      |                                                     ^
/tmp/Module_12_Custom_Types/custom_types.ixx:16:23: note: declared private here
   16 |         std::uint32_t m_color{0xFF000000};
      |                       ^
/tmp/Module_12_Custom_Types/utilities.ixx:25:58: error: 'x_position' is a private member of 'custom_types_struct::Pixel_P'
   25 |     fmt::println("Struct Pixel Position: ({}, {})\n", p1.x_position, p1.y_position);
      |                                                          ^
/tmp/Module_12_Custom_Types/custom_types.ixx:17:22: note: declared private here
   17 |         unsigned int x_position{0};
      |                      ^
/tmp/Module_12_Custom_Types/utilities.ixx:25:73: error: 'y_position' is a private member of 'custom_types_struct::Pixel_P'
   25 |     fmt::println("Struct Pixel Position: ({}, {})\n", p1.x_position, p1.y_position);
      |                                                                         ^
/tmp/Module_12_Custom_Types/custom_types.ixx:18:22: note: declared private here
   18 |         unsigned int y_position{0};
      |                      ^
/tmp/Module_12_Custom_Types/utilities.ixx:27:52: error: 'm_color' is a private member of 'custom_types_class::Pixel_P'
   27 |     fmt::println("Class Pixel Color: {:#010x}", p2.m_color);
      |                                                    ^
/tmp/Module_12_Custom_Types/custom_types.ixx:31:23: note: implicitly declared private here
   31 |         std::uint32_t m_color{0xFF000000};
      |                       ^
/tmp/Module_12_Custom_Types/utilities.ixx:28:55: error: 'x_position' is a private member of 'custom_types_class::Pixel_P'
   28 |     fmt::println("Class Pixel Position: ({}, {})", p2.x_position, p2.y_position);
      |                                                       ^
/tmp/Module_12_Custom_Types/custom_types.ixx:32:22: note: implicitly declared private here
   32 |         unsigned int x_position{0};
      |                      ^
/tmp/Module_12_Custom_Types/utilities.ixx:28:70: error: 'y_position' is a private member of 'custom_types_class::Pixel_P'
   28 |     fmt::println("Class Pixel Position: ({}, {})", p2.x_position, p2.y_position);
      |                                                                      ^
/tmp/Module_12_Custom_Types/custom_types.ixx:33:22: note: implicitly declared private here
   33 |         unsigned int y_position{0};
      |                      ^
6 errors generated.
```

Showcasing the difference in accessibility between the two keywords. Thus, the variables are not accessible, unless
we go through member functions designated to access them. But, even those member functions have to be something the
developer intends to allow. Otherwise, there would be no way of access.

Overall, both `struct` and `class` can be used to create custom types. However, there default behavior gives some
insight to how they are used.

In general, `struct`'s are mainly used for Plain Old Data (POD) or Passive Data. Which is a simple bundle of related
variables that can vary independently without breaking complex rules. While `class`'s are mainly used for Active
Objects & Encapsulation. So, types that manage internal logic, maintain strict data invariants, hide implementation
details from the outside world, or leverages object-oriented design patterns.

> Additionally, C++ does not differentiate how memory is allocated for a `struct` or `class`. Both can either live
> in the stack or the heap, depending on how they are initiated.

Now, let us delve more into Encapsulation using our `Pixel` class.

### Member Functions to access `private` variables

In our following example we will be adding setters and getters to our `Pixel` class to be able to modify and access
data that is `private`. However, it should be noted that one should not always add setters and getters for every
data member. There should be a level of abstraction, that allows a user to modify the data without knowing what the
actual structure of the object is.

For this example though we will be adding them for all our `private` variables.

```c++
...
    class Pixel {
        uint32_t m_color{0xFF000000};
        unsigned int pos_x{0};
        unsigned int pos_y{0};
    
    public:
        // Setters
        auto set_color(const std::uint32_t &new_color) -> void {
            m_color = new_color;
        }

        auto set_x_position(const unsigned int &new_x_position) -> void {
            x_position = new_x_position;
        }

        auto set_y_position(const unsigned int &new_y_position) -> void {
            y_position = new_y_position;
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
...
```

It should be noted that for our setters, we are passing the values by reference. While for our getters, we are
making the functions themselves `const`. The main purpose due to the nature of a getter function. A getter function
is not meant to modify data, simply return the desired information. Thus, adding the `const` keyword to the end of the
function declaration ensures the compiler to flag any code within the function's definition that modifies the data
members. Protecting the programmer from an inadvertent mistake.

### Constructors

Now let us look at methods to initialize data variables when we declare a new object. To do this, we use
constructors. Which are special member functions that are automatically called when an object of a class is created.
The primary purpose is to initialize the object's data members and allocate resources, ensuring the object starts
its life in a valid state.

> Constructors need to be `public` if one wants them to create objects.

The constructor will have the same name as the `class`.

```c++
...
    class Pixel {
        ...
    
    public:
        Pixel(const std::uint32_t color, const unsigned int x, const unsigned int y) {
            m_color = color;
            x_position = x;
            y_position = y;
        }
        ...
    };
...
```

By setting up a constructor, we lose the ability to simply declare a new object without using the proper initialization.
Therefore, `custom_type_class::Pixel p;` would result in a compiler error. Since there exists a proper way to initialize
a new object of type `Pixel`. To be able to use the previous syntax to declare and "initialize" a new object, we need to
define a `default` constructor. To do so we add the following:

```c++
...
    class Pixel {
        ...
    
    public:
        Pixel() = default;
    
        Pixel(const std::uint32_t color, const unsigned int x, const unsigned int y) {
            m_color = color;
            x_position = x;
            y_position = y;
        }
        ...
    };
...
```

In general, it is best practice to initialize the data members in the `class`. Since, the compiler may, in some
cases, call the default initializer. But if the data members are not initialized, junk data would be stored and
could result in undefined behavior if used unintentionally.

#### Constructor Initializer Lists (Inside `class` definition)

A constructor initialization list (or member initialization list) in C++ is a syntax used in a class constructor to
directly initialize member variables, base classes, and reference/`const` members before the constructor's opening
brace (`{}`) runs.

We do this by adding a semicolon (`:`) after the constructor's parameter list, followed by comma-separated member
initializations. Example using previous example:

```c++
...
    class Pixel {
        ...
    
    public:
        Pixel() = default;
    
        Pixel(const std::uint32_t color, const unsigned int x, const unsigned int y) : m_color(color), x_positon(x), 
                y_postion(y) 
        {
            // Consturctor's body
        }
        ...
    };
...
```

Regardless of the order you list members inside the colon line, C++ always initializes base classes and member
variables in the **exact order they are declared in the `class` definition**. Then destroys them in reverse order. But
it is best practice to define the member variables in the order defined in the `class` definition

##### Why should it be used?

1. Direct initialization v.s. Assignment
   - Inside the body:
     - The object's member is first *default-constructed* and then an assignment operation is performed inside the body
     - Meaning two operations occurred
   - In the initialization list:
     - The member is constructed directly with the target value in a single operation
2. Mandatory for `const` and Reference Members:
   - Variables marked `const` or reference types (`&`) cannot be assigned values later inside the constructor body
     - They must be initialized when they are created
3. Better performance with Complex Objects
   - For heavy `class` types (like `std::vector`, custom `class`, etc.), avoiding a redundant default constructor call
     followed by an assignment operator can significantly improve runtime efficiency
4. Base Class Initialization
   - Derived classes use an initialization list to explicitly pass arguments to the base class's constructor
5. No Default
   - Also necessary, if the member variables pertain to a `class` that does not have a default constructor

#### Copy Constructors

A copy constructor in C++ is a special member function that initializes a new object as an exact copy of an existing
object of the same class. If one does not have an explicit copy constructor defined for our custom object, the compiler
is going to generate one.

Its standard signature takes a `const` reference to another object of the same type, example below:

```c++
...
    class Pixel {
        ...
    
    public:
        ...
        // Custom Copy Constructor
        Pixel(const Pixel &object): m_color{object.m_color}, x_position{object.x_position},
                                     y_position{object.y_position} {};
    
        // Using the Copy Constructor made by the compiler
        Pixel(const Pixel &object) = default;
        ...
    };
...
```

When called, the compiler invokes the copy constructor automatically in several common scenarios:

- Direct or Copy Initialization:
  - Creating a new object from an existing one
    - such as: `Pixel new_pixel(old_pixel);` or `Pixel new_pixel = old_pixel;`
- Passing by Value
  - Passing an object as an argument to a function parameter that is not a reference or pointer
- Returning by Value
  - Returning a local object from a function when copy elision (RVO) is not applied

Examples below:

```c++
// Passing by value
void process_pixel(custom_types_class::Pixel p) {
    fmt::println("Processing Pixel: color={}, position=({}, {})", p.get_color(), p.get_x_position(), p.get_x_position());
}

// Return by value
custom_types_class::Pixel create_pixel() {
    custom_types_class::Pixel p{0xFFF00000, 30, 50};
    return p;
}

// Copying an object in a collection (std::vector)
custom_types_class::Pixel p{0xFFF00000, 30, 50};
std::vector<custom_types_class::Pixel> pixels;
pixels.push_back(p);

// Explicit Copy Constructor
custom_types_class::Pixel p5(p);
```

##### Shallow Copy v.s. Deep Copy

If one does not want to write a copy constructor, the compiler generates an implicit (default) copy constructor.
Knowing and understanding how it copies data is critical for memory safety.

- Shallow Copy (Default Constructor)
  - Default constructor performs a member-by-member copy
    - For basic types (`int`, `std::string`, etc.) this is acceptable
  - However, if a `class` holds a raw pointer to heap memory, a shallow copy only copies the memory address
    - Both objects will point to the exact same memory
      - Leading to data corruption or a crash when both destructors try to free that memory
- Deep Copy (User-defined)
  - When managing raw dynamic memory or system resources (like file handles)
    - One must write a custom copy constructor
  - A deep copy allocates brand-new memory for the new object
    - Copies the underlying data into it so both remain completely independent

##### Best Practice

Some things to keep in mind, not a comprehensive list, mainly minor tips:

- Always pass by `const` reference
  - Passing objects by value would trigger an infinite loop of copy constructor calls
  - Using `const` ensures the source object is not accidentally modified
- Follow the "Rule of Three/Five/Zero"
  - If you write a custom copy constructor to manage resources
    - One should also define a destructor and a copy assignment operator (`operator=`), along with move operations in
      Modern C++ (Future Topic)
    - In fact, use smart pointers or standard containers so the compiler's default copy behavior works safely
      - Without manual memory management (Rule of Zero)
- Disable Copying When Needed
  - If a class represents a unique resource that should never be copied
    - Explicitly delete it using the syntax: `Pixel(const Pixel&) = delete;`

### Destructors

A destructor is also a special function in C++ `class`. It is automatically executed when an object goes out of
scope or is explicitly deleted. While a constructor initializes an object when it is created, a destructor handles
the cleanup, acting as the "opposite" of a constructor to release resources like dynamic memory, file pointers, or
network connections.

Destructors also have a specific syntax when being declared.

```c++
...
    class Pixel {
        ...
    
    public:
        ...
        // Destructor
        ~Pixel();
        ...
    };
...
```

- Like a constructor, a destructor shares the exact same name as the `class` but is prefixed with a tilde `~`
- Has no arguments or return type
- Is automatically invoked
  - Very rarely called manually
  - Compiler tends to call it automatically when a stack object leaves its scope
    - Or when `delete` is called on a heap pointer
- Objects are destroyed in the exact reverse order of their construction (Last-in, First-out)

The compiler tends to make a default constructor, even if we do not define one. Which is more than enough, especially
if we are only working with basic variables (`int`, `float`, etc.) or standard containers (`std::string`, `std::vector`,
etc.). Since the compiler cleans up stack-allocated variables automatically.

However, if we are working with raw pointers, open system files, or work with multithreading. It is essential for a
custom destructor, since we need to manually deallocate the memory. In order to prevent memory leaks.

### Copy Assignment Operator (`=`)

The copy assignment operator, not to be confused with the copy constructor, is used to copy the **value(s)** from one
object to another *of the same type*.

It should be noted not to confuse the syntax `=` for a copy assignment and copy constructor, since, both use the `=`
symbol. The example below gives examples:

```c++
Pixel p{0xFFFFFF00, 0, 0}; // Three-Argument Constructor
Pixel p1{p}; // Copy Constructor
Pixel p2{}; // Default Constructor
p2 = p; // Assignment
Pixel p3 = p2; // Copy Constructor
```

Fortunately, copy construction is easy to distinguish from copy assignment. If a new object is being defined, a
constructor is being called, not an assignment. If the object already exists and the operator`=` is involved, it is an
assignment.

Let us apply this to our existing `Pixel` example:

```c++
...
    class Pixel {
        ...
    
    public:
        ...
        // Copy Assignment Operator
        Pixel& operator=(const Pixel &other) {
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
        ...
    };
...
```

Let us look at the syntax:

```c++
class-name return-type operator=( parameter-list ) *function-body*
```

- `return-type`
  - Could be any type, but `&` is favored in order to allow chaining assignments
- `operator=`
  - copy assignment operator
- `parameter-list`
  - A parameter list of only one parameter
    - Typically either:
      - `class-name`
      - `class-name&`
      - `const class-name&`
      - `volatile class-name&`
      - `const volatile class-name&`
    - Could also not have a default argument
- `function-body`
  - The function body of the copy assignment operator
  - Does not have to be included in the class definition

We should now be able to run our previous example and see the outcome:

```c++
#include <fmt/format.h>

import custom_types;

auto main() -> int {
    fmt::println("Assignment demo");
    custom_types_class::Pixel p{0xFFFFFF00, 0, 0}; // Three-Argument Constructor
    [[maybe_unused]] custom_types_class::Pixel p1{p}; // Copy Constructor
    custom_types_class::Pixel p2{}; // Default Constructor
    p2 = p; // Assignment
    custom_types_class::Pixel p3 = p2; // Copy Constructor
    
    return 0;
}
```

```terminaloutput
Assignment demo
Pixel Created!
Pixel Copied!
Pixel copy-assigned
Pixel Copied!
~Pixel()
~Pixel()
~Pixel()
~Pixel()
```

#### Working with Pointers

The previous examples deal with objects that are using stack memory. But what happens if we want our object to use
heap/dynamic memory as well. Well, this changes how we need to implement our copy assignment operator function.

```c++
...
    struct Position {
        unsigned int x_position{};
        unsigned int y_position{};
    };

    class Pixel {
        uint32_t m_color{0xFF000000};
        Position* m_pos{nullptr}; // Raw pointer for Position
        std::unique_ptr<Position> m_smart_pos; // Smart Pointer for Position
    
    public:
        Pixel() = default;
        Pixel(uint32_t color, unsigned int x, unsigned int y);
        
        // Copy constructor for deep copy
        Pixel(const Pixel& other);

        //Copy assignement operator
        Pixel& operator=(const Pixel& source) {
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
        }
        
        ~Pixel();
        
        // Getters and setters for color
        uint32_t get_color() const;
        void set_color(uint32_t color);

        // Getters and setters for raw pointer (m_pos)
        unsigned int get_x() const;
        unsigned int get_y() const;
        void set_x(unsigned int x);
        void set_y(unsigned int y);

        // Getters and setters for smart pointer (m_smart_pos)
        unsigned int get_smart_x() const;
        unsigned int get_smart_y() const;
        void set_smart_x(unsigned int x);
        void set_smart_y(unsigned int y);
    };
...
```

Raw and smart pointers each introduce distinct challenges in a copy assignment operator due to resource ownership.
Resources do not always map cleanly to the simple member-wise copying that C++ performs by default.

For raw pointers, since these types of pointers are just a memory address, relying on the compiler-generated copy
assignment operator results in a shallow copy. Breaking resource management:

- Double-free Crashes
  - Two objects end up pointing to the exact same heap allocation
  - When both objects are destroyed
    - `delete` is called twice on the same memory address
    - Resulting in undefined behavior
- Memory Leaks
  - Overwriting the destination object's pointer without deleting its old allocation first
    - Orphans that memory permanently
- Self-assignment Hazards
  - In self-assignment, if you delete `this->ptr` before allocating and copying from `other.ptr`
  - You destroy your own source data before you can copy it
- Weak Exception Safety
  - If you delete the old memory first and `new` throws `std::bad_alloc` while allocating the new copy
    - The object is left holding a dangling pointer in a corrupted state

For smart pointers, despite the automatic cleanup, their specific ownership semantics dictate whether copying is even
allowed or whether it creates unintended sharing

- `std::unique_ptr` Cannot be copied
  - Because `std::unique_ptr` enforces exclusive ownership
    - Its copy constructor and copy assignment operator are explicitly deleted (`=delete`)
  - Any class containing a `std::unique_ptr` automatically has its compiler generated copy assignment operator deleted
  - To make the class copyable
    - One must manually write a custom copy assignment operator that allocates a brand-new object and deep copies the
      pointed-to value
- `std::shared_ptr` Causes unintended aliasing
  - While `std::shared_ptr` works out of the box with the default copy assignment operator
    - Performing a shallow copy of ownership
  - If the class requires value semantics
    - Where modifying a variable (`x`) after assignment (`x = y`), should not affect (`y`)
    - Default `std::shared_ptr` behavior introduces subtle state bugs unless one manually clones the underlying data
- Polymorphic slicing (Cloning)
  - If a raw or smart pointer holds a base-class pointer pointing to a derived object
    - One cannot simply write a new pointer of the base-class inside the `operator=` function
    - As it slices off the derived part
    - One needs to implement a virtual `clone()` method on the hierarchy to copy it properly

To prevent this, a potential option is the "Copy and Swap Idiom". Which we will look at next.

#### Copy-And-Swap Idiom

The copy-and-swap idiom is a C++ design pattern used to implement the assignment operator (`=`) safely and without code
duplication.

It works by taking the right-hand side object **by value** (which invokes the copy or move constructor to create a
temporary local copy). Then swapping the internal resource of the current object with that temporary copy, letting the
temporary object's destructor clean up the old resources when exiting the function.

Thus, if the temporary object does somehow become corrupted, it does not affect the original object.

To properly implement, our class needs three existing pieces:

- copy constructor
- destructor
- non-throwing `swap` function

So our assignment operator function is rewritten as such:

```c++
...
    Pixel& operator= (const Pixel &other) {
        Pixel temp(other); // Creates a temporary Object
        swap(temp); // swap contents
        return this*;
    }
    
    void swap(Pixel& other) {
        std::swap(m_color, other.m_color);
        std::swap(m_pos, other.m_pos);
        std::swap(m_smart_pos, other.m_smart_pos);
    }
...
```

With the main benefits being:

- Strong Exception Safety
  - Because the copy happens *before* modifying `this*`
  - An exception leaves the original object completely intact
    - Since `swap` only exchanges pointers and primitives, thus cannot `throw`
- No code duplication
  - We reuse the constructor for copying and destructor for cleanup
  - Rather than rewriting allocation and deallocation logic inside the `operator=` function
- Automatic self-assignment safety
  - Assigning an object to itself safely copies, swaps, and destroys the copy
  - Without the need for an explicit check
- Unified Copy and Move Assign
  - In Modern C++, passing by value means the compiler uses the copy constructor
    - When given an `lvalue`
  - While using the move constructor
    - When given an `rvalue`
  - Handling both with one operator

Tradeoffs:

- Extra allocation
  - Since a constructor is called for the creation of the temporary object
    - It cannot reuse existing allocations
  - For performance-critical code
    - A custom assignment operator that reuses existing allocations, when possible, tend to be faster
- Custom `swap` requirements
  - One must define a custom `swap`, rather than calling `std::swap(*this, other)` directly in the `operator=` function
    - Since `std::swap()` itself relies on assignment operators and would cause infinite recursion

### `friends`

In C++, `friend` is a keyword that grants a specific external function or another class access to a class's `private`
and `protected` members.

Normally, `private` data is completely hidden from the outside world. But declaring a `friend` inside a class
selectively loosens encapsulation for trusted functions or classes without exposing those members publicly to the rest
of one's program.

Let us look at an example using our `Pixel` class:

```c++
class Pixel {
        friend class Canvas {
            public:
                void modify_pixel(Pixel &p, std::uint32_t new_color, unsigned int new_x, unsigned int new_y) {
                    // Directly access private members of Pixel
                    p.m_color = new_color;
                    p.m_pos_x = new_x;
                    p.m_pos_y = new_y;
                }
        
                void display_pixel(const Pixel &p) const {
                    fmt::println("Canvas displaying Pixel:\n\tcolor = 0x{:08X}\n\tposition = ({}, {})",
                        p.m_color,
                        p.m_pos_x,
                        p.m_pos_y);
                }
        };
    
        friend void print_pixel(const Pixel &p) {
            fmt::println("Pixel:\n\tcolor = 0x{:08X}\n\tposition = ({}, {})",
                        p.m_color,
                        p.m_pos_x,
                        p.m_pos_y);
        }
    
    public:
        Pixel (std::uint32_t color, unsigned int x, unsigned int y) : m_color{color}, m_pos_x{x}, m_pos_y{y} {
            fmt::println("Three-Argument Constructor");
        }
    
    private:
        std::uint32_t m_color{0xFFFFFF00};
        unsigned int m_pos_x{};
        unsigned int m_pos_y{};
    
};
```

In the example above, we have two types of `friend`s:

1. `friend` function
   - This is not a member function of the class
     - Yet can directly read and modify the class's internal variables
   - Can be a standalone global function
   - Or a member function of a different class
2. `friend` class
   - One can declare an entire class as a `friend`
     - Every member function of the `friend` class automatically gets access to the `private` and `protected` members

#### Important to Remember

- Controlled by the grantor
  - A class chooses its own friends
    - External functions or class' cannot declare itself a `friend` of another class
- Not mutual
  - If one class is a `friend` to another
    - The non-`friend` class is not automatically a `friend` class to the `friend` class
- Not Inherited
  - If a class is a `friend` to another
    - Classes that inherit from the `friend` class, are not `friend` to the base class
- Ignores access specifiers
  - Does not matter whether one puts a `friend` declaration under the following sections of a class:
    - `public`
    - `private`
    - `protected`
  - The behavior will be the same, regardless of where the `friend` is declared

#### Common Use Cases

Overusing `friend` can make code harder to maintain by breaking encapsulation. It is still standard practice for some
tasks:

- Operator overloading
  - Overloading operators such as `<<` (for `std::cout`)
  - Or `+` when the left-hand operand is not an object of one's class
- Tightly Coupled Data Structures
  - Allowing a container class (such as `LinkedList`) to access the internal pointers of its helper class
    - Without exposing the pointers to users
- Unit Testing
  - Letting test suites inspect or mock private internal states

## Constructor & Compiler Behavior

### No Constructors Defined

If one does not have a constructor in your `class`, the compiler will generate:

- A Default Constructor
- A Copy Constructor
  - These will be shallow copies

### Only a Default Constructor Defined

If one has a default constructor defined, the compiler will generate:

- A Copy Constructor
  - Shallow copies, as well

### Only a Copy Constructor

If one has a copy constructor only, the compiler will:

- Not generate any Constructor
  - Since we cannot create an object to copy, without something to copy from.
  - Thus, nothing is created

### Have a Single/Multi-Argument (Non-copy) Constructor

If one has a single or multi-argument constructor defined, the compiler will generate:

- A Copy Constructor

### Have a Default & Single/Multi-Argument Constructor

If we have both a default constructor and a single or multi-argument constructor, the compiler will generate:

- A Copy Constructor

## Constructor Delegation

Introduced in C++11, this feature allows one constructor to call another constructor within the same class using the
member initialization list. Centralizing shared initialization logic in a single primary constructor to eliminate
duplicate code.

### How does it work?

Instead of repeating member assignment or relying on a private `init()` helper function, a simpler constructor forwards
default arguments to a comprehensive "target" constructor.

```c++
    class Pixel {
        ...
    public:
        // Default Constructor
        Pixel() = default;
        
        // Constructor with color only, delegates to the three-argument constructor
        Pixel(const std::uint32_t m_color) : Pixel(m_color, 0, 0) {
            fmt::println("Color only constructor!");
        }
        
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
...
```

### Execution Order & Lifetime

- Target Constructor First
  - The target constructor runs completely, including both its member initializer list and its body
    - before control returns to the delegating constructor
- Delegating Body Second
  - Once the target constructor finishes
    - the body of the delegating constructor executes any remaining custom logic
- Object Lifetime
  - Because the target constructor finishes before the delegating constructor body starts
    - The object is considered fully constructed at that point
  - If the delegating constructor body throws an exception
    - The class destructor will automatically run

### Syntax Rules

We must specify constraints when delegating:

- Sole Initializer
  - Delegating call must be the only item in the member initializer list
  - Cannot initialize other member variables alongside
    - Though can assign to them inside the constructor body
- No Recursion
  - Constructors can form a delegation chain
    - But a cycle where constructors call each other directly or indirectly results in a compiler error or undefined
      behavior
- No Body Calls
  - Calling another constructor inside the constructor body does not delegate
    - Rather, it creates and immediately destroys a separate temporary object

## Explicit Constructors

An explicit constructor in C++ is a constructor declared with the keyword `explicit` to prevent the compiler from using
it for **implicit type conversions** and **copy-initialization**. By default, any constructor that can be called with a
single argument acts as a "converting constructor," allowing the compiler to silently convert that argument type into
an instance of your class.

Without `explicit`, the compiler automatically converts types behind the scenes when calling functions or using the
assignment operator (`=`) for initialization. Adding `explicit` forces one to construct the object directly.

### Why use the `explicit` keyword?

- Prevents silent bugs
  - Automatic conversions can mask mistakes
    - Such as passing a raw integer or float into a function expecting a specific object type
- Avoid hidden performance costs
  - Implicit conversions often create temporary objects in memory without making it obvious in the code
- Clarifies code intent
  - Requiring an explicit constructor call makes it obvious to anyone reading the code that a new object is being
    created

### Modern C++ Nuances

- Multi-Argument Constructors
  - Since C++11, `explicit` also applies to constructors with multiple parameters
    - Preventing them from being used with copy-list-initialization
- Default Arguments
  - Constructors with multiple parameters, where all but the first have default values
    - Can still act as single-argument converting constructor
    - Thus, must be marked `explicit`
- Conditional `explicit` (C++20)
  - The C++20 standard, allowed for conditional `explicit`
    - `explicit(bool)`
    - This enables or disables explicit behavior based on a compile-time constant expression

> In general, one should mark all single-argument constructors as `explicit` by default. Omitting the keyword only when
> an implicit conversion is genuinely natural and expected (such as c-string → std::string).

Example of this below:

```c++
    class Pixel {
        ...
    public:
        Pixel() = default;
        
        // Updated Constructor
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

    auto print_pixel(const Pixel &object) -> void {
        fmt::println("Pixel:");
        fmt::println("\tcolor = {:08X}", object.get_color());
        fmt::println("\tX Position: {}", object.get_x_position());
        fmt::println("\tY Position: {}\n", object.get_y_position());
    }
...
```

With the `explicit` keyword the following example will fail to compile:

```c++
#include <fmt/format.h>

auto main() -> int {
    std::uint32_t color{0xFFC1AB00};
    fmt::println("\nExplict Conversion Example");
    // If the One-Argument Constructor is explicit, this will not compile
     print_pixel(color);
    
    return 0;
}
```

Which, for me, outputs the following:

```terminaloutput
error: reference to type 'const Pixel' could not bind to an lvalue of type 'std::uint32_t' (aka 'unsigned int')
      |     print_pixel(color);
      |                                       ^~~~~
note: passing argument to parameter 'object' here
      |     auto print_pixel(const Pixel &object) -> void {
      |                                          ^
1 error generated.
```

If I were to remove the `explicit` keyword, the following would occur:

```terminaloutput
Explict Conversion Example
Three-argument Constructor!
Color only constructor!
Pixel:
	color = FFC1AB00
	X Position: 0
	Y Position: 0

~Pixel()
```

The program compiles and runs.

## Explicit Object Parameters (C++23)

Explicit object parameters, also known as "deducing `this`" is a C++23 feature that allows one to explicitly declare
the object parameter (the `this` pointer) as the first parameter of a non-static member function.

Instead of relying on an implicit, hidden `this` pointer, one prefixes the first parameter with the `this` keyword.
Most would label the keyword with the name `self`. **If added to a member function, this declaration has to be the first
parameter in the list, if any.**

In previous C++ standards, member functions (functions with-in a `class`) would have a hidden `this` parameter. Now,
it is being made explicit, if one desires. So, it would look like the following:

```c++
class Pixel {
    void increment_x_position() {
        this->x_position++; // Tradtional C++ style
    }
    
    // Modern C++23 style
    void increment_y_position(this Pixel& self) {
        self.y_positon++;
    }
};
```

> It should be noted that a member function that uses an explicit object parameter, cannot use the `this` keyword as
> a pointer. One must interact directly with the parameter named, in the example above it would be through `self`.

### Recursive Lambda's

This also works for making lambda's recursive. Since lambdas are translated into anonymous classes with an implicit
`operator()`, they previously (to C++23) could not call themselves. With explicit object parameters, a lambda is
allowed to capture itself as a parameter, making recursion straightforward.

```c++
#include <print>

auto main() -> int {
    auto fib = [](this auto self, int n) -> int {
        return n <= 1 ? n : self (n - 1) + self (n - 2);
    };
    
    std::println("fib(10) = {}", fib(10));
    
    return 0;
}
```

### Rules and Restrictions

- Syntax Position:
  - The `this` keyword is only valid on the very first parameter of a non-static member function
- No Specifier on the Right:
  - Cannot combine explicit object parameters with traditional trailing cv-qualifiers or ref-qualifiers
    - Example: `void foo(this X self) const;`
      - Results in a compiling error
- Static or Virtual:
  - Functions utilizing an explicit object parameter **cannot** be marked `static` or `virtual`

---

## Writing and Reading Objects

We have previously covered file input/output, but we did not cover/use classes and objects. So, we will now explore how
to serialize data using custom objects, by either writing or reading to a file.

When writing and reading objects, there is a major concept we need to know beforehand. That being POD and Non-POD Types.

### POD and Non-POD Types

In C++, POD (Plain Old Data) types are raw data structures whose memory layout and lifecycle match C types. Allowing
them to be safely copied with `std::memcpy` or serialized as raw bytes. Can also be directly written to and read from a
file using `reinterpret_cast` and `sizeof()`. There is no need for additional memory management.

On the other hand, Non-POD types are objects with C++-specific abstractions—such as custom constructors, destructors,
or virtual functions—that require compiler-managed initialization and cleanup. They have dynamic memory and require
explicit serialization and deserialization.

#### Example of I/O for PODs

```c++
struct PODType {
    int id;
    double value;
};

bool write_pod(const std::filesystem::path &filename, const PODType &pod) {
    std::ofstream out_file(filename, std::ios::binary);
    
    if (!out_file) {
        return false;
    }
    
    out_file.write(reinterpret_cast<const char*>(&pod), sizeof(PODType));
    return out_file.good();
}

bool read_pod(const std::filesystem::path &filename, PODType &pod) {
    std::ifstream in_file(filename, std::ios::binary);
    
    if (!in_file) {
        return false;
    }
    
    in_file.read(reinterpret_cast<char*>(&pod), sizeof(PODType));
    return in_file.good();
}
```

Ignoring previous details we have already explained, we focus on `write_pod()` and `read_pod()` functions. We look at
the respective `write` and `read` lines. For `out_file.write()` we are utilizing `reinterpret_cast` to convert our POD
into bytes, since a `char` type is *a* byte, and `sizeof(PODType)` is obtaining the number of bytes our object takes.

Likewise, the `in_file.read()` is doing the similar work, converting the read information into bytes and accounting for
the size of `PODType`.

The following is an example:

```c++
    std::filesystem::path file_path =  R("/tmp/Module_12_Custom_Types/sample_pod_file.bin");
    pod_types::PODType pod = {34, 3.14159};

    // Write pod object to file
    if (pod_types::write_pod(file_path, pod)) {
        fmt::println("Wrote to file: {}", file_path.string());
    } else {
        fmt::println("Failed to write to file: {}", file_path.string());
    }

    pod_types::PODType read_pod;
    if (pod_types::read_pod(file_path, read_pod)) {
        fmt::println("\nRead from file: {}", file_path.string());
        fmt::println("read_pod:\n\tid = {}\n\tvalue = {}", read_pod.id, read_pod.value);
    } else {
        fmt::println("\nFailed to read from file: {}", file_path.string());
    }
```

This example outputs the following:

```terminaloutput
Wrote to file: /tmp/Module_12_Custom_Types/sample_pod_file.bin

Read from file: /tmp/Module_12_Custom_Types/sample_pod_file.bin
read_pod:
	id = 34
	value = 3.14159
```

#### Example I/O for Non-POD Types

For the following example, we are assuming the file has already been open. Thus, we are working with a stream that
already points to the file on our file system.

```c++
class Person {
    public:
        std::string name;
        int age;
    
        // Serialization function for a single person object
        void serialization(std::ofstream &ofs) const {
            std::size_t name_size = name.size();
            ofs.write(reinterpret_cast<const char*>(&name_size), sizeof(name_size));
            ofs.write(name.data(), name_size);
            ofs.write(reinterpret_cast<const char*>(&age), sizeof(age));
        }
    
        void deserialization(std::ifstream &ifs) {
            std::size_t name_size;
            
            ifs.read(reinterpret_cast<char*>(&name_size), sizeof(name_size));
            
            name.resize(name_size);
            
            // Read the name and age from file and store in the object's member data
            ifs.read(name.data(), name_size);
            ifs.read(reinterpret_cast<char*>(&age), sizeof(age));
        }
};
```

Our serialize function is going to take a stream and attempt to write data to it.

- We first need to provide information about the size of our `std::string` data
  - Thus, when reading from the file, we know how many bytes we need to allocate
  - To have a properly full object in memory
- Followed by the actual `std::string` data
- Then the `int` data

For our deserialization function, we will be:

- Reading the byte size of the `std::string` object that was stored
  - Saving the size into `name_size`
- We then resize (allocate) the member data (`name`) to the proper byte size
  - For the incoming data that will be stored
- Followed by the reading the data
  - Then storing the respective information in the proper member data

The following is an example, utilizing the class:

```c++
// Function to write a vector of person objects to a file
void write_persons_to_file(const std::vector<Person>& persons, const std::filesystem::path& file_path) {
    std::ofstream ofs(file_path, std::ios::binary);
    if (!ofs) {
        fmt::println("Failed to open file for writing: {}", file_path.string());
        return;
    }

    size_t vector_size = persons.size();
    ofs.write(reinterpret_cast<const char*>(&vector_size), sizeof(vector_size));

    for (const auto& p : persons) {
        p.serialize(ofs);
    }

    fmt::println("Serialized {} person(s) to file: {}", vector_size, file_path.string());
}


// Function to read a vector of person objects from a file
std::vector<Person> read_persons_from_file(const std::filesystem::path& file_path) {
    std::ifstream ifs(file_path, std::ios::binary);
    if (!ifs) {
        fmt::println("Failed to open file for reading: {}", file_path.string());
        return {};
    }

    size_t vector_size;
    ifs.read(reinterpret_cast<char*>(&vector_size), sizeof(vector_size));

    std::vector<Person> persons(vector_size);
    for (auto& p : persons) {
        p.deserialize(ifs);
    }

    fmt::println("Deserialized {} person(s) from file: {}", vector_size, file_path.string());
    return persons;
}
```

