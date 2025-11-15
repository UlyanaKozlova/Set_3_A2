#include <iostream>
#include <random>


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


int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::vector<int> v(n);
  for (int i = 0; i < n; i++) {
    std::cin >> v[i];
  }

  MergeSort(v, 0, n - 1, 15);
  for (int i = 0; i < n; i++) {
    std::cout << v[i] << " ";
  }
}