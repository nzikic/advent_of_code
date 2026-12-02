#include <algorithm>
#include <format>
#include <functional>
#include <iostream>
#include <map>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>

auto main() -> int {
  std::unordered_map<int, int> item_occurences;
  for (std::string line; std::getline(std::cin, line);) {
    if (line.empty())
      break;

    item_occurences[std::stoi(line)]++;
  }

  std::multimap<int, int, std::greater<int>> occurences_to_item{};
  for (auto [item, occurences] : item_occurences) {
    occurences_to_item.emplace(occurences, item);
  }

  const auto mul_id = [&](auto acc, const auto& item) {
    const auto [occurences, id] = item;
    (void)occurences;
    std::println("Item {} has {} occurences", id, occurences);
    return acc * id;
  };

  auto mul_top_3 = std::ranges::fold_left(occurences_to_item | std::views::take(3), 1, mul_id);
  auto mul_bottom_3 = std::ranges::fold_left(occurences_to_item | std::views::reverse | std::views::take(3), 1, mul_id);

  std::println("The product of the top 3 most common items is:    {}", mul_top_3);
  std::println("The product of the bottom 3 most common items is: {}", mul_bottom_3);

  return 0;
}
