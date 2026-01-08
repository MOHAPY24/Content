# Content - A simple build system

## WARNING!

This README is for the future full release of Content, which is currently under development. The features and instructions mentioned here may not be fully implemented or functional in the current version. Please refer to the latest documentation for the most accurate and up-to-date information.

Currently under Alpha 0.0.1, NONE of the features mentioned below are implemented yet.

## Overview
Content is a straightforward build system designed to simplify the process of automation by handling tasks such as compiling code, managing dependencies, and organizing project files in a english-like syntax through a DSL (Domain Specific Language) for Shell.

## Features
- **User-Friendly DSL**: Write build instructions in an easy-to-understand syntax.
- **Cross-Platform**: Compatible with various operating systems.
- **Extensible**: Easily add new features and functionalities.
- **Efficient Dependency Management**: Automatically tracks and manages dependencies.
- **Immutable Items**: Ensures that build items remain unchanged once created, enhancing reliability and consistency in builds.

## Installation
To install Content, clone the repository and build it using CMake:
```bash
git clone https://github.com/MOHAPY24/Content.git
cd Content
mkdir build
cd build
cmake ..
make
```

## Usage
Create a `ContentBuild` file in your project directory to define your build instructions. Here is an example:

```
! Sample ContentBuild file
set $CC "gcc";
compile $CC "main.c" -o "main";
```

Run the build process with the following command:
```bash
./Content ContentBuild
# or
./Content -p path/to/ContentBuild
```

## License
This project is licensed under the BSD 3-Clause License. See the [LICENSE](LICENSE) file for details.