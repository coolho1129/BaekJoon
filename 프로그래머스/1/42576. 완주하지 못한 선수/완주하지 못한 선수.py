from collections import Counter

def solution(participant, completion):
    result = list(Counter(participant) - Counter(completion))
    answer =  "".join(result)
    return answer