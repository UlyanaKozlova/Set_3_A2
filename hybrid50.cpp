#include <iostream>
#include <random>
#include <algorithm>
#include <chrono>

class ArrayGenerator {
public:
  std::vector<int> GenerateRandomArray(int length, int min, int max) {
    std::random_device random;
    std::mt19937 gen(random());
    std::uniform_int_distribution dist(min, max);

    std::vector<int> v(length);
    for (int i = 0; i < length; i++) {
      v[i] = dist(gen);
    }
    return v;
  }

  void SortDownArray(std::vector<int>& v) {
    std::ranges::sort(v, std::greater<int>());
  }

  void NearlySortedArray(std::vector<int>& v) {
    std::ranges::sort(v);
    int length = v.size();

    std::random_device random;
    std::mt19937 gen(random());
    std::uniform_int_distribution dist(0, length - 1);
    int swaps = length / 500;
    for (int i = 0; i < swaps; i++) {
      std::swap(v[dist(gen)], v[dist(gen)]);
    }
  }
};


class SortTester {

public:
  long long TestMerge(std::vector<int> v) {
    auto start = std::chrono::high_resolution_clock::now();
    MergeSort(v, 0, v.size() - 1, 0);
    auto elapsed = std::chrono::high_resolution_clock::now() - start;
    long long msec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
    return msec;
  }

  long long TestHybrid(std::vector<int> v, int step) {
    auto start = std::chrono::high_resolution_clock::now();
    MergeSort(v, 0, v.size() - 1, step);
    auto elapsed = std::chrono::high_resolution_clock::now() - start;
    long long msec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
    return msec;
  }

private:
  void InsertionSort(std::vector<int>& a, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
      int key = a[i];
      int j = i - 1;
      while (j >= left) {
        if (a[j] > key) {
          a[j + 1] = a[j];
          j--;
        } else {
          break;
        }
      }
      a[j + 1] = key;
    }
  }

  void Merge(std::vector<int>& a, int left, int middle, int right) {
    int n_left = middle - left + 1;
    int n_right = right - middle;

    std::vector<int> left_a(n_left);
    for (int i = 0; i < n_left; i++) {
      left_a[i] = a[i + left];
    }

    std::vector<int> right_a(n_right);
    for (int i = 0; i < n_right; i++) {
      right_a[i] = a[i + middle + 1];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n_left && j < n_right) {
      if (left_a[i] <= right_a[j]) {
        a[k] = left_a[i];
        i++;
      } else {
        a[k] = right_a[j];
        j++;
      }
      k++;
    }
    for (i; i < n_left; i++) {
      a[k] = left_a[i];
      k++;
    }
    for (j; j < n_right; j++) {
      a[k] = right_a[j];
      k++;
    }
  }


  void MergeSort(std::vector<int>& a, int left, int right, int step) {
    if (left >= right) {
      return;
    }

    if (right - left + 1 <= step) {
      InsertionSort(a, left, right);
      return;
    }

    int middle = left + (right - left) / 2;

    MergeSort(a, left, middle, step);
    MergeSort(a, middle + 1, right, step);
    Merge(a, left, middle, right);
  }
};


int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 100000;
  int min = 0;
  int max = 10000;

  ArrayGenerator g;
  std::vector<int> v = g.GenerateRandomArray(n, min, max);

  std::vector<int> down_v = v;
  g.SortDownArray(down_v);

  std::vector<int> nearly_sorted_v = v;
  g.NearlySortedArray(nearly_sorted_v);

  SortTester sort_tester;
  int step = 50;
  for (int i = 500; i < n; i += 100) {
    std::vector v_current(v.begin(), v.begin() + i);
    std::vector down_v_current(down_v.begin(), down_v.begin() + i);
    std::vector nearly_sorted_v_current(nearly_sorted_v.begin(), nearly_sorted_v.begin() + i);
    std::cout << i << " " << sort_tester.TestHybrid(v_current,step) << " " << sort_tester.TestHybrid(down_v_current, step) << " " <<
        sort_tester.TestHybrid(nearly_sorted_v_current, step) << std::endl;
  }
}