#include <array>
#include <iostream>
using namespace std;

void print_array(array<int, 5> values) {
  for (int i = 0; i < values.size(); i++) {
    cout << values[i] << " ";
  }
  cout << endl;
}
array<int, 5> selection_sort(array<int, 5> values) {
  int minpos;
  int temp;
  for (int i = 0; i < values.size(); i++) {
    minpos = i;
    for (int j = i; j < values.size(); j++) {
      if (values[minpos] > values[j]) {
        minpos = j;
      }
    }
    temp = values[i];
    values[i] = values[minpos];
    values[minpos] = temp;
  }
  return values;
}

int main() {
  array<int, 5> values = {5, 4, 3, 2, 1};
  print_array(values);
  values = selection_sort(values);
  cout << "Sorted Values: " << endl;
  print_array(values);
  return 0;
}
