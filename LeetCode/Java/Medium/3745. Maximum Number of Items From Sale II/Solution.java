 import java.util.*;

class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        int maxFactor = 0;
        for (int[] item : items) {
            maxFactor = Math.max(maxFactor, item[0]);
        }

        // Count occurrences of each factor
        int[] freq = new int[maxFactor + 1];
        for (int[] item : items) {
            freq[item[0]]++;
        }

        // Compute how many other items have a factor divisible by f
        int[] divisibleCount = new int[maxFactor + 1];
        for (int f = 1; f <= maxFactor; f++) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= maxFactor; multiple += f) {
                divisibleCount[f] += freq[multiple];
            }
            // Exclude the item itself (i != j)
            divisibleCount[f]--;
        }

        // Sort items by price ascending to prioritize cheapest items
        Arrays.sort(items, (a, b) -> Integer.compare(a[1], b[1]));

        int minPrice = items[0][1];
        long totalItems = 0;
        long remainingBudget = budget;

        for (int[] item : items) {
            int factor = item[0];
            int price = item[1];
            int gain = divisibleCount[factor];

            if (gain <= 0) continue;

            // If buying 2 single-value copies of the cheapest item is cheaper or equal
            // to buying 1 double-value copy here, stop using boosted copies.
            if (price >= 2L * minPrice) break;

            long canBuy = Math.min((long) gain, remainingBudget / price);
            totalItems += canBuy * 2;
            remainingBudget -= canBuy * price;

            if (remainingBudget < price) break;
        }

        // Spend any leftover budget on the overall cheapest item (1 copy per purchase)
        totalItems += remainingBudget / minPrice;

        return (int) totalItems;
    }
}