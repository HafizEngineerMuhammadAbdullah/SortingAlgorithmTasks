#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

/* Implement Quick Sort Firstly
   Quick Sort Algorithm
.  key Idea behind this Algorithm are as follows :
.  Steps to follow to Perform Quick Sort :-
1. Pick(select/choose) the Pivot element(here we always take the last element as
the Pivot element).
=> Basically,Pivot element is a special element in the array on the basis of
which the whole array is to be sorted.
2. Partition the array on the basis of Pivot element in such a way that all the
lesser(smaller) elements than the Pivot are placed on the left side of the pivot
& all the larger(greater) elements than the pivot are placed on the right side
of the pivot.
3. After placing the Pivot element in it's correct position in the sorted
array.Recursively call for the left & right half of array again & again until
the entire array becomes sorted. . Time Complexity for Average,Best & Practical
Cases : O(nlogn) (same as Merge Sort algorithm). Time Complexity for Worst Cases
: O(n^2) . Space Complexity : O(1) (efficient than Merge Sort because Merge Sort
uses extra space for merging)
*/

// function to perform partition
int partition(vector<int> &arr, int st, int end) {
  // idx => used to place a smaller(lesser) element in it's correct place
  int idx = st - 1;
  int pivot = arr[end]; // pick the last element of array as the pivot element
  // make a place to push the smaller elements at the first half of array
  for (int j = st; j < end; j++) {
    if (arr[j] < pivot) {
      idx++;
      swap(arr[j], arr[idx]);
    }
  }
  // make a place to store the Pivot element in it's correct position in the
  // sorted array
  idx++;
  swap(arr[idx], arr[end]);
  return idx; // return the pivot Index
}
// Function to perform Quick Sort Algorithm
void quickSort(vector<int> &arr, int st, int end) {
  // Implicit BASE CASE:
  if (st < end) {
    int pivIdx = partition(arr, st, end);
    // Recursively call for the left half of array
    quickSort(arr, st, pivIdx - 1);
    // Recursively call for the right half of array
    quickSort(arr, pivIdx + 1, end);
  }
}

/* Implement Merge Sort Algorithm to Sort the Array
   Key Idea behind this Algorithm are as follows:-
   Steps to follow to Perform Merge Sort Algorithm :-
1. Basically,Merge Sort is a Recursion & Divide & Conquer based Algorithm that
repeatedly divides the array into two halves until the array contains only
single element.
2. To divide the array into two parts,we calculate mid using the specific
formula and on the basis of which we divide the array into two halves.
3. After dividing the Array when the single element remains ,since the single
element needs not to divide further , we start merging the array by comparing
the two Sorted Parts of array (left & right half) with the help of Backtracking
&  push the lowest(lesser/smaller) element into a new temporary array firstly &
then push the largest(greater/highest) into a temporary array.
4. We  keep doing this until get an entire array to be Sorted Array.
. Time complexity : O(nlogn)(for all the cases like best,average & Worst)
. Space Complexity : O(n) (if we ignore recursion call stack)(extra space is
required for merging)
*/

// function to merge the Two Sorted array & store it into a temporary vector.
void merge(vector<int> &arr, int st, int mid, int end) {
  // create a temporary vector that store the resulting sorted order of array by
  // combining the two Sorted array.
  vector<int> temp;
  // i => points towards the starting position of the left half of array
  // j => points towards the starting position of the right half of array
  // traversal pointers
  int i = st;      // traverse on the left half of array
  int j = mid + 1; // traverse on the right half of array
  while (i <= mid && j <= end) {
    // if lesser element is present on the half of array,push it into temporary
    // vector
    if (arr[i] <= arr[j]) {
      temp.push_back(arr[i]);
      i++;
    } else {
      temp.push_back(arr[j]);
      j++;
    }
  }

  // if the traversing on the left half is remaining(incomplete),traverse the
  // left half
  while (i <= mid) {
    temp.push_back(arr[i]);
    i++;
  }
  // if the traversing on the right half is remaining(incomplete),traverse the
  // right half
  while (j <= end) {
    temp.push_back(arr[j]);
    j++;
  }

  // copy the temporary vector elements(sorted elements) back to the original
  // array
  for (int idx = 0; idx < temp.size(); idx++) {
    arr[idx + st] = temp[idx];
  }
}
// function to Perform Merge Sort
void mergeSort(vector<int> &arr, int st, int end) {
  // Implicit BASE CASE (keep dividing until the single element is left)
  if (st < end) {
    // calculate mid firstly
    int mid = st + (end - st) / 2;
    // Recursively call for the left half of array to sort left half
    mergeSort(arr, st, mid);
    // Recursively call for the right half of array to sort right half
    mergeSort(arr, mid + 1, end);

    // Merge Two Sorted halves of array
    merge(arr, st, mid, end);
  }
}
// function to Print Array
void printArr(const vector<int> &arr) {
  int n = arr.size();
  for (int i = 0; i < n; i++) {
    cout << arr[i] << " ";
  }
  cout << endl;
}

void instructions() {
  cout << "Choose Sorting Algorithm:\n";
  cout << "1. Quick Sort\n2. Merge Sort\n";
}
void performSort(vector<int> &arr, int choice) {

  if (choice == 1) {
    quickSort(arr, 0, arr.size() - 1);
  } else if (choice == 2) {
    mergeSort(arr, 0, arr.size() - 1);
  } else {
    cout << "Invalid choice! Defaulting to Quick Sort.\n";
    quickSort(arr, 0, arr.size() - 1);
  }
}
int main() {
  cout
      << "\n \t \t \t \t \t \t \t Quick Sort & Merge Sort Implementation in C++"
      << endl;
  cout << "\n \t \t \t \t \t \t "
          "\t==============================================="
       << endl;

  unsigned int size;
  cout << "Enter the size of Array : ";
  cin >> size;
  vector<int> arr(size);
  cout << "Enter the elements in an Array : ";
  for (size_t i = 0; i < size; i++) {
    cin >> arr[i];
  }
  cout << endl;
  if (arr.empty()) {
    cout << "Array is empty. Nothing to sort.\n";
    return 0;
  }
  // display Array before sorting
  cout << "Array before Sorting : ";
  printArr(arr);
  // call(invoke) Quick Sort Algorithm
  // quickSort(arr, 0, arr.size() - 1);
  int choice;
  instructions();
  cin >> choice;
  performSort(arr, choice);
  // display Array after sorting
  cout << "Array after Sorting : ";
  printArr(arr);
}