from collections import defaultdict

class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        allowed = defaultdict(set)
        for old, new in mappings:
            allowed[old].add(new)
        
        m, n = len(s), len(sub)
        return any(
            all(s[i + j] == sub[j] or s[i + j] in allowed[sub[j]] for j in range(n))
            for i in range(m - n + 1)
        )
        