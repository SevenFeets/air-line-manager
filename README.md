## Airline Manager (C Project)

This repository contains a simple **Airline Manager** implemented in **C**.
It manages basic airline-related entities such as airports, flights, planes, dates, and an airport manager, and is designed as a console application.

### Features
- **Airport management**: Create and manage airports.
- **Flight management**: Add and manage flights between airports.
- **Plane management**: Represent planes and associate them with flights.
- **Date handling**: Work with flight and scheduling dates.
- **File utilities**: Basic helpers for saving and loading data.

> The main source files are in the `Project1` directory (`Airline.c`, `Airport.c`, `Flight.c`, `Plane.c`, `Date.c`, etc.).

### Project Structure
- `HW3_final.sln` – Visual Studio solution.
- `Project1/Project1.vcxproj` – C project file.
- `Project1/*.c`, `Project1/*.h` – Source and header files for the airline manager.
- `x64/Debug/` – Build artifacts (not needed for understanding the code).

### Requirements
- **Compiler**: Any C99-compatible compiler (e.g. MSVC via Visual Studio, GCC, Clang).
- **Recommended**: Visual Studio on Windows (solution and project files are already provided).

### Building and Running (Visual Studio)
1. Open `HW3_final.sln` in **Visual Studio**.
2. Ensure the configuration is set to `Debug` and the platform to `x64` (or as configured in the solution).
3. Build the solution:
   - From the menu: **Build → Build Solution**.
4. Run the program:
   - From the menu: **Debug → Start Without Debugging** or press `Ctrl + F5`.

### Building from Command Line (Generic)
If you prefer a manual build with a C compiler and do not use the Visual Studio project:

```bash
cd Project1
gcc -std=c99 -Wall -Wextra -o airline_manager *.c
./airline_manager
```

> Note: On Windows with `gcc` from MinGW or similar, the executable will be `airline_manager.exe`.

### Contributing
This is a small educational project, but you are welcome to:
- Improve error handling and validations.
- Extend the data model (more flight details, passengers, tickets, etc.).
- Add tests or better documentation for each module.

### License
You may adapt or reuse this code for learning and personal projects. Add a formal license here (e.g. MIT) if needed.


