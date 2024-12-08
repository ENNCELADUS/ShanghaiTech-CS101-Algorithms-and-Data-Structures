import heapq
from typing import List, Tuple

def min_questions(categories: List[Tuple[int, int]]) -> int:
    even_pq = []
    odd_pq = []
    
    for freq, count in categories:
        if count % 2 == 0:
            heapq.heappush(even_pq, (freq, count))
        else:
            heapq.heappush(even_pq, (freq, count - 1))
            heapq.heappush(odd_pq, (freq, 1))
    
    def process_queue(pq):
        total = 0
        while len(pq) > 1:
            f1, c1 = heapq.heappop(pq)
            f2, c2 = heapq.heappop(pq)
            total += f1 * c1 + f2 * c2
            heapq.heappush(pq, (f1 + f2, (c1 + c2) // 2))
        return total
    
    total = process_queue(even_pq)
    
    # Process odd queue
    while odd_pq:
        if even_pq:
            f1, c1 = heapq.heappop(odd_pq)
            f2, c2 = heapq.heappop(even_pq)
            total += f1 * c1 + f2 * c2
            heapq.heappush(even_pq, (f1 + f2, (c1 + c2 + 1) // 2))
        else:
            total += process_queue(odd_pq)
    
    # Process any remaining items in even_pq
    if even_pq:
        total += process_queue(even_pq)
    
    return total

# Read input
m = int(input())
categories = [tuple(map(int, input().split())) for _ in range(m)]

# Compute and print result
result = min_questions(categories)
print(result)
