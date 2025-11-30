cmake_minimum_required(VERSION 3.16)


target_sources(main-cli
  PUBLIC
    "cli-main.cpp"
    "frontend.cpp"
    "backend.cpp"
)
target_sources(main-gui
  PUBLIC
    "gui-main.cpp"
    "frontend.cpp"
    "backend.cpp"
)
