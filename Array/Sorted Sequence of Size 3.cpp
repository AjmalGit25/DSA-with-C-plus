#include <iostream>
#include <vector>
#include <climits>
using namespace std;

vector<int> find3Numbers(vector<int>& arr) {
    int first = INT_MAX;
    int second = INT_MAX;
    int prevFirst = INT_MAX;
    
    for (int x : arr) {
        if (x <= first) {
            first = x;
        }
        else if (x <= second) {
            second = x;
            prevFirst = first;
        }
        else {
            return {prevFirst, second, x};
        }
    }
    
    return {};
}

int main() {
    vector<int> arr = {12, 11, 10, 5, 6, 2, 30};
    
    vector<int> ans = find3Numbers(arr);
    
    for (int x : ans) cout << x << " ";

    return 0;
}

/*

Problem: Given an arr[], find any subsequence of 3 elements such that arr[i] < arr[j] < arr[k] and i < j < k

Company: Amazon, Walmart, FactSet

-----------------------------------------------------------------------------
This is a classic DSA problem called Longest Increasing Subsequence (LIS).

*/