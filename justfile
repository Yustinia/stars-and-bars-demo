# List recipes
default:
    just --list

# Build Star and Bar
build:
    clang++ -std=c++23 -o StarAndBar Main.cpp

# Run Star and Bar
run: build
    ./StarAndBar
