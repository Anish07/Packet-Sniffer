
project(packet_sniffer LANGUAGES C)
add_executable(packet_sniffer src/main.c)
target_compile_definitions(packet_sniffer PRIVATE _GNU_SOURCE)
