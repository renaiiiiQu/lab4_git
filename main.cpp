#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

void bubbleSort(std::vector<int>& numbers) {
    for (std::size_t end = numbers.size(); end > 1; --end) {
        bool swapped = false;
        for (std::size_t i = 1; i < end; ++i) {
            if (numbers[i - 1] > numbers[i]) {
                std::swap(numbers[i - 1], numbers[i]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void insertionSort(std::vector<int>& numbers) {
    for (std::size_t i = 1; i < numbers.size(); ++i) {
        const int value = numbers[i];
        std::size_t position = i;
        while (position > 0 && numbers[position - 1] > value) {
            numbers[position] = numbers[position - 1];
            --position;
        }
        numbers[position] = value;
    }
}

void shellSort(std::vector<int>& numbers) {
    for (std::size_t gap = numbers.size() / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < numbers.size(); ++i) {
            const int value = numbers[i];
            std::size_t position = i;
            while (position >= gap && numbers[position - gap] > value) {
                numbers[position] = numbers[position - gap];
                position -= gap;
            }
            numbers[position] = value;
        }
    }
}

void selectionSort(std::vector<int>& numbers) {
    for (std::size_t position = 0; position + 1 < numbers.size(); ++position) {
        std::size_t smallest = position;
        for (std::size_t i = position + 1; i < numbers.size(); ++i) {
            if (numbers[i] < numbers[smallest]) {
                smallest = i;
            }
        }
        if (smallest != position) {
            std::swap(numbers[position], numbers[smallest]);
        }
    }
}

int main() {
    std::cout << "1. Bubble sort\n2. Insertion sort\n3. Shell sort\n"
                 "4. Selection sort\nChoose a method: ";
    int method = 0;
    if (!(std::cin >> method) || method < 1 || method > 4) {
        std::cerr << "Invalid sorting method.\n";
        return 1;
    }

    constexpr int maxSize = 10000;
    std::cout << "Number of elements (1-" << maxSize << "): ";
    int size = 0;
    if (!(std::cin >> size) || size < 1 || size > maxSize) {
        std::cerr << "Invalid array size.\n";
        return 1;
    }

    std::vector<int> numbers(static_cast<std::size_t>(size));
    std::cout << "Enter " << size << " integers: ";
    for (int& number : numbers) {
        if (!(std::cin >> number)) {
            std::cerr << "Expected an integer for each element.\n";
            return 1;
        }
    }

    switch (method) {
        case 1:
            bubbleSort(numbers);
            break;
        case 2:
            insertionSort(numbers);
            break;
        case 3:
            shellSort(numbers);
            break;
        case 4:
            selectionSort(numbers);
            break;
    }

    std::cout << "Sorted array:";
    for (const int number : numbers) {
        std::cout << ' ' << number;
    }
    std::cout << '\n';
}
