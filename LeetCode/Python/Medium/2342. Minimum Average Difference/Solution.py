class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        n = len(nums)
        total_sum = sum(nums)
        prefix_sum = 0
        
        min_diff = float('inf')
        ans_index = 0
        
        for i, num in enumerate(nums):
            prefix_sum += num
            left_avg = prefix_sum // (i + 1)
            
            right_count = n - i - 1
            right_avg = (total_sum - prefix_sum) // right_count if right_count > 0 else 0
            
            diff = abs(left_avg - right_avg)
            if diff < min_diff:
                min_diff = diff
                ans_index = i
                if min_diff == 0:
                    return ans_index
                    
        return ans_index