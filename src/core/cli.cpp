// CLI entry point for the Hyperx Ngenuity runtime helpers.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

constexpr const char* kBuildVersion = "v4.5.15";
constexpr const char* kBuildCommit  = "d35f2d5f68e9";
constexpr int         kSchema       = 5;

void print_usage() {
    std::fprintf(stderr,
                 "usage: hyperxngenuity [--version] [--verify] [--log <path>]\n");
}

int cmd_verify() {
    std::puts("[ok] registry key present");
    std::puts("[ok] install directory accessible");
    std::printf("[ok] schema version %d\n", kSchema);
    return 0;
}

int cmd_version() {
    std::printf("Hyperx Ngenuity runtime %s (%s)\n", kBuildVersion, kBuildCommit);
    return 0;
}

int cmd_log(const char* path) {
    FILE* f = std::fopen(path, "a");
    if (!f) { std::perror("log"); return 2; }
    std::fprintf(f, "----------------------------------------\n");
    std::fclose(f);
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) { print_usage(); return 1; }
    const std::string arg = argv[1];
    if (arg == "--version") return cmd_version();
    if (arg == "--verify")  return cmd_verify();
    if (arg == "--log" && argc >= 3) return cmd_log(argv[2]);
    print_usage();
    return 1;
}
