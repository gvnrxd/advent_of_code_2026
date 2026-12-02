#include <stdio.h>
#include <stdlib.h>

// Function declaration (prototype)

// Comparator function to sort
// the array in ascending order
int cmp(const void *a, const void *b);

// Function to find the lower_bound of Target
int lower_bound(int arr[], int count, int target);
// Function to find the upper_bound of Target
int upper_bound(int arr[], int count, int target);

// Function to find the frequency
// of an element in the array
int findFrequency(int arr[], int count, int target);

// Utility function to print frequency
// of each distinct element of the array
void UtilFindFreqArr(int arrp[], int count);

int main() {
  int capacity = 10;
  int count = 0;
  int *arr = malloc(capacity * sizeof(int));

  FILE *file = fopen("crateNumbers.txt", "r");

  // If file DNE exit print error and exit program
  if (file == NULL) {
    perror("crateNumbers.txt");
    return 1;
  }

  // How many characters each line can hold
  char line[5];
  int crateNumber;

  while (fgets(line, sizeof line, file) != NULL) {
    if (sscanf(line, "%d", &crateNumber) == 1) {
      // Store line number in crateNumber
      // printf("%d\n", crateNumber);
      if (count == (capacity)) {
        capacity *= 2;
        int *temp = realloc(arr, (capacity) * sizeof(int));
        if (temp == NULL) {
          free(arr); // Handle allocation error
          return 1;
        }
        arr = temp;
      }

      arr[count] = crateNumber;
      count++;
    }
  }

  // Prints the sorted array
  // for (int i = 0; i < count; i++) {
  //   printf("%d\n", arr[i]);
  // }

  if (ferror(file)) {
    perror("Error reading crateNumbers.txt");
    fclose(file);
    return 1;
  }

  fclose(file);

  printf("There are %d total crates\n", count);

  UtilFindFreqArr(arr, count);

  free(arr); // Free dynamically allocated memory

  return 0;
}

// 3.Function Definitions
int cmp(const void *a, const void *b) { return (*(int *)a - *(int *)b); }

int lower_bound(int arr[], int count, int target) {
  // Stores minimum possible
  // value of the lower_bound
  int low = 0;

  // Stores maximum possible
  // value of the lower_bound
  int high = count;

  // Calculate the upper_bound
  // of X using binary search
  while (low < high) {
    int mid = low + (high - low) / 2;

    if (target <= arr[mid]) {
      high = mid;
    } else {
      low = mid + 1;
    }
  }

  return low;
}

int upper_bound(int arr[], int count, int target) {
  int low = 0;
  int high = count;

  while (low < high) {
    int mid = low + (high - low) / 2;

    if (target >= arr[mid]) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }

  return low;
}

int findFrequency(int arr[], int count, int target) {
  int UPPERBOUND = upper_bound(arr, count, target);

  int LOWERBOUND = lower_bound(arr, count, target);

  return (UPPERBOUND - LOWERBOUND);
}

void UtilFindFreqArr(int arr[], int count) {
  int first = 0;
  int first_fq = 0;
  int second = 0;
  int second_fq = 0;
  int third = 0;
  int third_fq = 0;

  int least1 = 0;
  int least1_fq = 0;
  int least2 = 0;
  int least2_fq = 0;
  int least3 = 0;
  int least3_fq = 0;

  int product_of_3_most;
  int product_of_3_least;

  qsort(arr, count, sizeof(int), cmp);

  for (int i = 0; i < count;) {
    int frequency = findFrequency(arr, count, arr[i]);

    if (frequency > first_fq) {
      third = second;
      third_fq = second_fq;

      second = first;
      second_fq = first_fq;

      first = arr[i];
      first_fq = frequency;
    } else if (frequency > second_fq) {
      third = second;
      third_fq = second_fq;

      second = arr[i];
      second_fq = frequency;
    } else if (frequency > third_fq) {
      third = arr[i];
      third_fq = frequency;
    }

    if (least1_fq == 0 || frequency < least1_fq) {
      least3 = least2;
      least3_fq = least2_fq;

      least2 = least1;
      least2_fq = least1_fq;

      least1 = arr[i];
      least1_fq = frequency;
    } else if (frequency < least2_fq) {
      least3 = least2;
      least3_fq = least2_fq;

      least2 = arr[i];
      least2_fq = frequency;
    } else if (frequency < least3_fq) {
      least3 = arr[i];
      least3_fq = frequency;
    }

    // Shows how many times each number appears
    // printf("%d appears %d times\n", arr[i], frequency);

    i++;

    while (i < count && arr[i] == arr[i - 1]) {
      i++;
    }
  }

  printf("\nThe 3 numbers that appeared most are:\n1st: %d (%d times)\n2nd: %d "
         "(%d times)\n3rd: %d (%d times)",
         first, first_fq, second, second_fq, third, third_fq);

  product_of_3_most = first * second * third;
  printf("\n\nMost Product: %d", product_of_3_most);

  printf(
      "\nThe 3 numbers that appeared least are:\n1st: %d (%d times)\n2nd: %d "
      "(%d times)\n3rd: %d (%d times)",
      least1, least1_fq, least2, least2_fq, least3, least3_fq);

  product_of_3_least = least1 * least2 * least3;
  printf("\n\nLeast Product: %d", product_of_3_least);
}
