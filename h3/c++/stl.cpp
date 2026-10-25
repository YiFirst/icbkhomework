#include <iostream>
#include <set>
#include <vector>

int main() {
    std::vector<int> v = {3, 1, 4, 1, 5, 3, 9, 2, 6, 5};

    std::cout << "原始 vector: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';

    std::set<int> s(v.begin(), v.end());

    std::vector<int> result(s.begin(), s.end());

    std::cout << "去重 vector: ";
    for (int x : result) std::cout << x << ' ';
    std::cout << '\n';

    return 0;
}