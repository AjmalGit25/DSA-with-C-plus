#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;


// ------------------------------------
// Return Subsequence Array
// ------------------------------------
vector<int> findIncreasingSubsequence(vector<int>& arr, int k) {
    int n = arr.size();
    if (n < k) return {};
    
    vector<int> tails;
    vector<int> parent(n, -1);
    vector<int> tailIndex;
    
    for (int i = 0; i < n; i++) {
        int pos = lower_bound(tails.begin(), tails.end(), arr[i]) - tails.begin();
        
        if (pos > 0) 
            parent[i] = tailIndex[pos - 1];
        
        if (pos == tails.size()) {
            tails.push_back(arr[i]);
            tailIndex.push_back(i);
        }
        else {
            tails[pos] = arr[i];
            tailIndex[pos] = i;
        }
        
        if (tails.size() >= k) {
            vector<int> ans;
            int idx = tailIndex[k - 1];

            while (idx != -1) {
                ans.push_back(arr[idx]);
                idx = parent[idx];
            }

            reverse (ans.begin(), ans.end());

            if (ans.size() == k) return ans;
        }
    }
    
    return {};
}



// ------------------------------------
// Return Subsequence Size
// ------------------------------------
int lengthOfLIS(vector<int>& arr) {
    vector<int> tails;

    for (int x : arr) {
        int pos = lower_bound(tails.begin(), tails.end(), x) - tails.begin();

        if (pos == tails.size())
            tails.push_back(x);
        else
            tails[pos] = x;
    }

    return tails.size();
}

int main() {
    vector<int> arr = {4,2,1,4,3,4,5,8,15};

    vector<int> ans = findIncreasingSubsequence(arr, 6);
	for (int x : ans) cout << x << " ";
	
	cout << endl << lengthOfLIS(arr);

    return 0;
}

/*

Problem: Given an arr[], find any subsequence of k elements such that arr[i] < arr[i+1] < arr[i+3]

Company: Amazon, Walmart, FactSet

-----------------------------------------------------------------------------
This is a classic DSA problem called Longest Increasing Subsequence (LIS).

-----------------------------------------------------------------------------

Only LIS length  		-> tails
Actual LIS sequence 	-> tails + parent + tailIndex

*/