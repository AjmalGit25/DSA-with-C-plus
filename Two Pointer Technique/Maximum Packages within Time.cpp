#include <iostream>
#include <vector>
#include <climits>
#include <numeric>
using namespace std;

int maxPackages (vector<int>& arr, int totalTime) {
	int n = arr.size();

	if (n < totalTime)
		return accumulate(arr.begin(), arr.end(), 0);

	int left = 0;
	int windowSum = 0;
	int ans = INT_MIN;


	for (int i = 0; i < n; i++) {
		windowSum += arr[i];                // Expand

		if (i - left + 1 == totalTime) {
			ans = max (ans, windowSum);     // Calculate
			windowSum -= arr[left];         // Shrink
			left++;
		}
	}

	return ans;
}


int main() {
	vector<int> arr = {2, 1, 3, 5, 0, 1, 4};
	int totalTime = 3;
	
	cout << "\nGiven items (arr[]: ";
	for (int i : arr) cout << i << " ";
	
	cout << "\nGiven total Time: " << totalTime << endl;
	
	cout << "The maximum number of packages the agent\ncan deliver within total Time is: " << maxPackages(arr, totalTime);

	return 0;
}