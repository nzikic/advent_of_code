#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <string_view>

constexpr auto distance(std::string_view waypoints, char current, char next) -> size_t {
  const auto it_current = std::ranges::find(waypoints, current);
  const auto it_next = std::ranges::find(waypoints, next);

  auto d = std::distance(it_current, it_next);
  return d > 0 ? d : waypoints.size() + d;
}

auto run(std::string_view waypoints, std::string_view program) -> size_t {
  char current = 'r';
  return std::ranges::fold_left(program, 0, [&](auto acc, auto next) {
    const auto d = distance(waypoints, current, next);
    current = next;
    return acc + d;
  });
}

auto rearrange_program(std::string_view waypoints, std::string_view program) -> std::string {
  std::string rearranged{};
  rearranged.reserve(program.size());

  rearranged.append(std::ranges::count(program, 'r'), 'r');
  for (const auto c : waypoints | std::views::drop(1) | std::views::reverse) {
    rearranged.append(std::ranges::count(program, c), c);
  }

  return rearranged;
}

int main() {
  std::string program;
  std::getline(std::cin, program);
  if (program.empty()) {
    std::cerr << "No program provided" << std::endl;
    return 1;
  }

  constexpr std::string_view waypoints = "roygbv";

  std::println("Total regular distance is    : {}", run(waypoints, program));
  std::println("Total reorganized distance is: {}", run(waypoints, rearrange_program(waypoints, program)));

  return 0;
}
