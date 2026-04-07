# 🚀 Dynamic Programming Roadmap with Smart Algorithm Steps

> A **topic-wise DP roadmap** written in a **sorted algorithm format** so every problem becomes easy to understand and revise.

---

# 🧠 UNIVERSAL DP ALGORITHM (Use for Every Problem)

## ✅ Smart DP Steps

```text
1) Identify STATE → what variables change?
2) Identify CHOICES → what options do I have?
3) Write RECURSION
4) Add BASE CASE
5) Store answer in DP array (Memoization)
6) Convert into loops (Tabulation)
7) Optimize space if possible
```

### 🎯 Golden DP Formula

```text
state = minimum changing parameters
answer = best among all choices
```

---

# 🟢 EASY DP TOPICS (Foundation)

> Goal: Build DP thinking from recursion

---

## 1) Fibonacci ⭐

### 🧩 Algorithm Thinking

```text
f(n) = f(n-1) + f(n-2)
```

### ✅ Smart Steps

* state → n
* choice → solve n-1 and n-2
* base → n <= 1
* store dp[n]
* convert to loop

---

## 2) Climbing Stairs ⭐⭐

### 🧩 Algorithm

```text
dp[i] = dp[i-1] + dp[i-2]
```

### ✅ Smart Steps

* state = stair index
* choices = 1 step / 2 step
* answer = sum of both ways
* same as Fibonacci pattern

---

## 3) Frog Jump ⭐⭐

### 🧩 Algorithm

```text
dp[i] = min(
   dp[i-1] + abs(h[i]-h[i-1]),
   dp[i-2] + abs(h[i]-h[i-2])
)
```

### ✅ Smart Steps

* state = current stone
* choices = jump 1 or 2
* answer = minimum energy

---

## 4) House Robber ⭐⭐⭐

### 🧩 Algorithm

```text
dp[i] = max(
   take current + dp[i-2],
   skip current + dp[i-1]
)
```

### ✅ Smart Steps

* state = house index
* choices = rob / skip
* no adjacent allowed
* classic take-not-take DP

---

## 5) Unique Paths ⭐⭐

### 🧩 Algorithm

```text
dp[i][j] = dp[i-1][j] + dp[i][j-1]
```

### ✅ Smart Steps

* state = cell (i,j)
* move = up + left reverse thinking
* answer = ways from top-left

---

# 🟡 MEDIUM DP TOPICS (Pattern Based)

> Goal: Learn reusable interview patterns

---

# 🔹 PATTERN 1: TAKE / NOT TAKE

## 6) Subset Sum ⭐⭐⭐

### 🧩 Algorithm

```text
dp[i][target] = take || notTake
```

### ✅ Smart Steps

* state = index + target
* choice = include current / exclude
* base = target == 0

---

## 7) 0/1 Knapsack ⭐⭐⭐

### 🧩 Algorithm

```text
dp[i][W] = max(
   value[i] + dp[i-1][W-weight[i]],
   dp[i-1][W]
)
```

### ✅ Smart Steps

* state = item + remaining capacity
* choices = pick / skip
* answer = maximum profit

---

## 8) Coin Change ⭐⭐⭐

### 🧩 Algorithm

```text
ways = take same coin + skip coin
```

### ✅ Smart Steps

* if infinite use → stay on same index
* if single use → move next index

---

# 🔹 PATTERN 2: STRING DP

## 9) LCS ⭐⭐⭐

### 🧩 Algorithm

```text
if s1[i]==s2[j]
   1 + dp[i-1][j-1]
else
   max(dp[i-1][j], dp[i][j-1])
```

### ✅ Smart Steps

* state = i,j
* compare both strings
* match → diagonal
* no match → max of left/up

---

## 10) Edit Distance ⭐⭐⭐

### 🧩 Algorithm

```text
1 + min(insert, delete, replace)
```

### ✅ Smart Steps

* state = i,j
* choices = 3 operations
* answer = minimum operations

---

# 🔹 PATTERN 3: LIS FAMILY

## 11) LIS ⭐⭐⭐

### 🧩 Algorithm

```text
if arr[j] < arr[i]
   dp[i] = max(dp[i], 1 + dp[j])
```

### ✅ Smart Steps

* state = current index
* check previous smaller values
* build longest chain

---

# 🔴 HARD DP TOPICS (Advanced)

> Goal: Master state transitions

---

## 12) Palindrome Partitioning ⭐⭐⭐

### 🧩 Algorithm

```text
try every cut position
ans = 1 + solve(nextCut)
```

### ✅ Smart Steps

* state = start index
* choice = partition at every valid palindrome
* answer = minimum cuts

---

## 13) Matrix Chain Multiplication ⭐⭐⭐

### 🧩 Algorithm

```text
for every k in i to j
   cost = left + right + multiplication cost
```

### ✅ Smart Steps

* state = i,j
* choice = every partition point
* answer = minimum multiplication cost

---

## 14) Tree DP ⭐⭐⭐

### 🧩 Algorithm

```text
solve(left) + solve(right)
combine answers
```

### ✅ Smart Steps

* define answer per node
* ask what node returns to parent
* combine child states

---

## 15) Bitmask DP (TSP) ⭐⭐⭐

### 🧩 Algorithm

```text
dp[mask][node]
```

### ✅ Smart Steps

* state = visited cities + current city
* choice = visit unvisited city
* answer = minimum total path

---

# ⚡ SMART RECOGNITION TRICKS

## ✅ If problem says...

### 🔹 Count ways

Use:

* Fibonacci DP
* Grid DP
* Coin change

### 🔹 Minimum / Maximum

Use:

* Knapsack
* Frog jump
* Path sum

### 🔹 Subsequence

Use:

* Take / not take DP
* LCS family

### 🔹 Partition

Use:

* MCM
* Palindrome DP
* Burst balloons

---

# 🎯 FAST INTERVIEW SOLVING TEMPLATE

```text
1. Write recursion first
2. Identify repeated states
3. Add memoization
4. Convert into tabulation
5. Optimize memory
```

---

# 🏆 FINAL MUST MASTER ORDER

```text
Fibonacci
→ Climbing stairs
→ Frog jump
→ House robber
→ Subset sum
→ 0/1 knapsack
→ LCS
→ LIS
→ MCM
→ Tree DP
→ Bitmask DP
```

---

> 🚀 This format is made for **quick revision + algorithm-first understanding**, so you can directly convert every topic into code easily.
