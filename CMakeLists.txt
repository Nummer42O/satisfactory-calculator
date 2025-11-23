cmake_minimum_required(VERSION 3.16)
project(satisfactory-calculator)


add_executable(main)
target_sources(main
  PUBLIC
    "resource.cpp"
    "main.cpp"
)
