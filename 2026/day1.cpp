#include <libs/util.hpp>

// Helper struct
struct counter { U64 value; U64 frequency = 0; };

void part1(std::span<counter> input_counter);
void part2(std::span<counter> input_counter);

std::vector<counter> process_input(const std::span<const std::string> input);

template <typename CMP>
U64 compute_solution(std::span<counter> input_counter, const CMP& cmp);

int main() {
  const std::vector<std::string> input = aoc::getLineInput<std::string>("input/day1.dat");
  std::vector<counter> input_counter = process_input(input);
  part1(input_counter);
  part2(input_counter);
  return 0;
}

////////////////////////////////////////////////////////////////////////////////////////

// Produce frequency mapping
std::vector<counter> process_input(const std::span<const std::string> input) {
  // Convert strings to integers
  std::vector<U64> converted_input;
  converted_input.reserve(input.size());
  for (const auto& str : input) {
    converted_input.push_back(aoc::to_u64(str));
  }

  // Construct mapping of value and frequency
  std::vector<counter> input_counter(std::ranges::max(converted_input));
  for (const auto value : converted_input) {
    counter& c = input_counter[value];
    if (c.frequency == 0) {
      c.value = value;
    }
    ++c.frequency;
  }

  // Remove empty cells
  std::erase_if(input_counter, [](const counter& c) {return c.frequency == 0;});

  return input_counter;
}

template <typename CMP>
U64 compute_solution(std::span<counter> input_counter, const CMP& cmp) {
  std::partial_sort(input_counter.begin(), input_counter.begin() + 3, input_counter.end(), cmp);
  return input_counter[0].value * input_counter[1].value * input_counter[2].value;
}

void part1(std::span<counter> input_counter) {
  // Top 3 most common
  const U64 solution = compute_solution(input_counter, [](const counter& c1, const counter& c2) {return c1.frequency > c2.frequency;});
  std::cout << "Part1: " << solution << std::endl;
}

void part2(std::span<counter> input_counter) {
  // Top 3 least common
  const U64 solution = compute_solution(input_counter, [](const counter& c1, const counter& c2) {return c1.frequency < c2.frequency;});
  std::cout << "Part2: " << solution << std::endl;
}

