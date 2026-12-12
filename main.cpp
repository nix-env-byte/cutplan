#include <algorithm>
#include <cctype>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Part {
  string label;
  int length;
};
struct Board {
  int free;
  vector<Part> parts;
};

int main() try {
  int stock, kerf;
  if (!(cin >> stock >> kerf) || stock < 1 || stock > 1000000 || kerf < 0 ||
      kerf >= stock)
    throw runtime_error("First line: stock length and nonnegative kerf in mm");
  vector<Part> parts;
  long long need = 0;
  string name;
  while (cin >> name) {
    int size, count;
    if (!(cin >> size >> count) || size < 1 || size > stock || count <= 0 ||
        count > 5000 || parts.size() + count > 5000 ||
        !all_of(name.begin(), name.end(), [](unsigned char c) {
          return isalnum(c) || c == '-' || c == '_';
        }))
      throw runtime_error(
          "Expected label length quantity; maximum 5000 pieces");
    parts.insert(parts.end(), count, Part{name, size});
    need += 1LL * size * count;
  }
  if (parts.empty())
    throw runtime_error("No parts");
  stable_sort(parts.begin(), parts.end(),
              [](const Part &a, const Part &b) { return a.length > b.length; });
  // Adding one kerf to both bin capacity and each part charges only internal
  // gaps.
  const int capacity = stock + kerf;
  const size_t lower = (need + parts.size() * kerf + capacity - 1) / capacity;
  vector<Board> best;
  for (const auto &p : parts) {
    size_t chosen = best.size();
    for (size_t j = 0; j < best.size(); ++j)
      if (best[j].free >= p.length + kerf &&
          (chosen == best.size() || best[j].free < best[chosen].free))
        chosen = j;
    if (chosen == best.size())
      best.push_back({capacity, {}});
    best[chosen].free -= p.length + kerf;
    best[chosen].parts.push_back(p);
  }
  // Search smaller bin counts only when the greedy plan misses the lower bound.
  size_t nodes = 0;
  bool proven = best.size() == lower;
  for (size_t n = lower; n < best.size() && parts.size() <= 40; ++n) {
    vector<Board> trial(n, Board{capacity, {}});
    auto place = [&](auto &&self, size_t pos) -> bool {
      if (++nodes > 250000)
        return false;
      if (pos == parts.size())
        return true;
      set<int> tried;
      const auto &p = parts[pos];
      for (auto &b : trial) {
        if (b.free < p.length + kerf || !tried.insert(b.free).second)
          continue;
        b.free -= p.length + kerf;
        b.parts.push_back(p);
        if (self(self, pos + 1))
          return true;
        b.parts.pop_back();
        b.free += p.length + kerf;
        if (b.parts.empty() || nodes > 250000)
          break;
      }
      return false;
    };
    if (place(place, 0)) {
      best = move(trial);
      proven = true;
      break;
    }
    if (nodes > 250000)
      break;
    if (n + 1 == best.size())
      proven = true;
  }
  cout << "{\"stock_mm\":" << stock << ",\"kerf_mm\":" << kerf
       << ",\"minimum_proven\":" << (proven ? "true" : "false")
       << ",\"board_count\":" << best.size() << ",\"parts_mm\":" << need
       << ",\"boards\":[";
  for (size_t j = 0; j < best.size(); ++j) {
    if (j)
      cout << ',';
    cout << "{\"remaining_mm\":" << best[j].free << ",\"cuts\":[";
    bool sep = false;
    for (const auto &p : best[j].parts) {
      if (sep)
        cout << ',';
      cout << "{\"label\":\"" << p.label << "\",\"mm\":" << p.length << "}";
      sep = true;
    }
    cout << "]}";
  }
  cout << "]}\n";
  return !cout;
} catch (const exception &e) {
  cerr << e.what() << '\n';
  return 1;
}
