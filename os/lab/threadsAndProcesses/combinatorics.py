def subsets_r(items:list[int],index:int=0,cur:list[int] = [],res:list[list[int]]|None=None):
  if res is None:
    res = []

  if index >= len(items):
    res.append(cur.copy())
    return res

  cur.append(items[index])
  subsets_r(items,index+1,cur,res)
  cur.pop()
  subsets_r(items,index+1,cur,res)

  return res

def subsets_itr(s:list[int]):
  res = []
  n = len(s)
  for i in range(2**n):
    cur = []
    for j in range(n):
      if (i & (1 << j)) > 0:
        cur.append(s[j])
    res.append(cur)
  return res

def permutations_r(items:list[int],cur:list[int]=[],visited:set[int]=set(),res:list[list[int]]|None=None):
  if res is None:
    res = []
  
  if len(cur) == len(items):
    res.append(cur.copy())
    return res
  
  for i in range(len(items)):
    if items[i] in visited:
      continue
    visited.add(items[i])
    cur.append(items[i])
    permutations_r(items,cur,visited,res)
    visited.remove(items[i])
    cur.pop()

  return res

def permutations_itr(items:list[int]):
  res = []
  stack = [(items, [])]
  while stack:
    remaining, cur = stack.pop()
    if not remaining:
      res.append(cur)
      continue
    for i in range(len(remaining)):
      stack.append((remaining[:i] + remaining[i+1:], cur + [remaining[i]]))
  return res

def combinations_r(items:list[int],k:int,index:int=0,cur:list[int]=[],res:list[list[int]]|None=None):
  if res is None:
    res = []

  if len(cur) == k:
    res.append(cur.copy())
    return res
  remaining = len(items) - index
  if remaining + len(cur) < k:
    return res
  
  for i in range(index,len(items)):
    cur.append(items[i])
    combinations_r(items,k,i+1,cur,res)
    cur.pop()

  return res

def combinations_itr(items:list[int],k:int):
  res = []
  stack = [(0, [])]
  while stack:
    index, cur = stack.pop()
    if len(cur) == k:
      res.append(cur)
      continue
    remaining = len(items) - index
    if remaining + len(cur) < k:
      continue
    for i in range(index, len(items)):
      stack.append((i + 1, cur + [items[i]]))
  return res

def arrangements_r(items:list[int],k:int,cur:list[int]=[],visited:set[int]=set(),res:list[list[int]]|None=None):
  if res is None:
    res = []

  if len(cur) == k:
    res.append(cur.copy())
    return res

  for i in range(len(items)):
    if items[i] in visited:
      continue
    visited.add(items[i])
    cur.append(items[i])
    arrangements_r(items,k,cur,visited,res)
    visited.remove(items[i])
    cur.pop()

  return res

def arrangements_its(items:list[int],k:int):
  res = []
  stack = [(items,[])]

  while stack:
    remaining,cur = stack.pop()

    if len(cur) == k:
      res.append(cur)
      continue

    for i in range(len(remaining)):
      stack.append((remaining[:i]+remaining[i+1:],cur+[remaining[i]]))
  
  return res
    
def main():
  s = [1,2,3,4]
  k=3
  print("Initial set: ", s)
  print(f"Arrangements iterative for {len(s)} choose {k} ({len(arrangements_its(s,k))})",arrangements_its(s,k))
  print(f"Arrangements recursive for {len(s)} choose {k} ({len(arrangements_r(s,k))})",arrangements_r(s,k))
  print(f"Combinations iterative for {len(s)} choose {k} ({len(combinations_itr(s,k))})",combinations_itr(s,k))
  print(f"Combinations recursive for {len(s)} choose {k} ({len(combinations_r(s,k))})",combinations_r(s,k))
  print(f"Permutations iterative ({len(permutations_itr(s))}): ",permutations_itr(s))
  print(f"Permutations recursive ({len(permutations_r(s))}): ",permutations_r(s))
  print(f"Subsets iterative ({len(subsets_itr(s))}): ", subsets_itr(s))
  print(f"Subsets recursive ({len(subsets_r(s))}): ", subsets_r(s))


if __name__ == "__main__":
  main()