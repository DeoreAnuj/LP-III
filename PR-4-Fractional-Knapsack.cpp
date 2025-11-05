#include <iostream>
#include <algorithm>
using namespace std;

struct Item {
    float weight, value;
};

// Compare items according to value/weight ratio
bool compare(Item a, Item b) {
    float r1 = a.value / a.weight;
    float r2 = b.value / b.weight;
    return r1 > r2; // sort in descending order
}

float fractionalKnapsack(Item items[], int n, float capacity) {
    // Sort items by value/weight ratio
    sort(items, items + n, compare);

    float totalValue = 0.0f;

    for (int i = 0; i < n; i++) {
        if (capacity == 0) break;

        if (items[i].weight <= capacity) {
            // Take full item
            capacity -= items[i].weight;
            totalValue += items[i].value;
        } 
        else {
            // Take fraction of item
            float fraction = capacity / items[i].weight;
            totalValue += items[i].value * fraction;
            capacity = 0;
        }
    }

    return totalValue;
}

int main() {
    int n;
    float capacity;

    cout << "Enter number of items: ";
    cin >> n;

    Item items[n];
    for (int i = 0; i < n; i++) {
        cout << "Enter weight and value of item " << i + 1 << ": ";
        cin >> items[i].weight >> items[i].value;
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    float maxValue = fractionalKnapsack(items, n, capacity);
    cout << "Maximum value in Knapsack = " << maxValue << endl;

    return 0;
}

