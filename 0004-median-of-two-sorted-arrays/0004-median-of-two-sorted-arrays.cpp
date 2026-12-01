class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // Always binary search the shorter array
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size(), n = nums2.size();
        int total = m + n;
        int half = (total + 1) / 2;  // size of the left partition
        int lo = 0, hi = m;

        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;  // elements taken from nums1
            int j = half - i;            // elements taken from nums2

            int left1  = (i == 0) ? INT_MIN : nums1[i - 1];
            int right1 = (i == m) ? INT_MAX : nums1[i];
            int left2  = (j == 0) ? INT_MIN : nums2[j - 1];
            int right2 = (j == n) ? INT_MAX : nums2[j];

            if (left1 <= right2 && left2 <= right1) {
                // Valid partition found
                if (total % 2 == 1) {
                    return max(left1, left2);
                }
                return (max(left1, left2) + (double)min(right1, right2)) / 2.0;
            } else if (left1 > right2) {
                hi = i - 1;  // too many from nums1, move left
            } else {
                lo = i + 1;  // too few from nums1, move right
            }
        }
        return 0.0;  // unreachable given the constraints
    }
};