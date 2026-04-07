// 🧠 UNIVERSAL HARD DP STATE-DESIGN FRAMEWORK

// Whenever you see a DP problem, follow these 5 steps in order.

// ⚡ 1) WHAT VARIABLES CHANGE? → DP STATE

// This is the most important step.

// 👉 Ask:

// What information changes after every move / decision?

// Those changing values become your state variables.

// 🎯 Common DP State Types
// 🔹 Single index

// Used in subsequence / LIS / House Robber

// dp[i]

// Meaning:
// dp[i]=best answer using first i elements

// 🔹 Two variables

// Used in strings / grids / intervals

// dp[i][j]

// Examples:

// LCS → prefixes
// matrix path → cell
// palindrome → interval
// 🔹 Multi-variable

// Used in advanced problems

// dp[i][sum][flag]

// or

// dp[mask][u]
// 🧠 Example: TSP

// Changing values:

// visited cities
// current city

// So state:
// dp[mask][u]

// ⚡ 2) WHAT ARE ALL CHOICES? → TRANSITION

// After fixing state, ask:

// From this state, what decisions can I make?

// Each decision creates transition.

// 🎯 Common Choice Patterns
// 🔹 Take / Not Take

// Used in:

// subset sum
// knapsack
// subsequence DP
// dp[i]=max(take,not take)

// 🔹 Move directions

// Used in grids

// up / left / right / diagonal
// 🔹 Split point

// Used in interval DP

// try every k between i and j
// dp[i][j]=min k (dp[i][k]+dp[k+1][j])

// 🔹 Choose next node

// Used in graph / bitmask DP

// ⚡ 3) DOES ANSWER DEPEND ON INTERVAL / TREE / MASK / STRING?

// This step tells you which DP family it belongs to.

// This is how you recognize pattern fast ⚡

// 🎯 Pattern Recognition Table
// Pattern	DP Type
// prefix/suffix/string compare	String DP
// choose subsequence	Subsequence DP
// node + children	Tree DP
// visited set	Bitmask DP
// split range	Interval DP
// DAG path	Graph DP
// two players	Game DP
// 🧠 Example Recognition
// Problem:

// Minimum cuts palindrome partition

// Keyword:

// partition substring range

// 👉 instantly = Interval / String DP

// State:
// dp[i]=min cuts till i

// ⚡ 4) CAN STATE BE COMPRESSED?

// This is where optimization starts 🚀

// Ask:

// Do I really need all dimensions?
// 🎯 Compression Patterns
// 🔹 2D → 1D

// Subset Sum:

// dp[i][sum]

// becomes

// dp[sum]
// 🔹 Keep only previous row

// LCS / knapsack / grid DP

// 🔹 Rolling arrays
// prev[]
// curr[]
// ⚡ 5) CAN RECURRENCE BE OPTIMIZED?

// This is advanced DP skill ⭐⭐⭐

// After writing recurrence, ask:

// Can I reduce transition cost?
// 🎯 Optimization Families
// 🔹 Binary Search DP

// LIS

// Normal:

// O(N²)

// Optimized:

// O(N log N)
// 🔹 Prefix Sum Optimization

// Range DP / partition DP

// 🔹 Convex Hull Trick

// For recurrence like:
// dp[i]=min j<i (dp[j]+cost(j,i))
// 🔹 Monotonic Queue DP
// Sliding window transitions

// 🚀 COMPLETE HARD DP SOLVING TEMPLATE

// Use this every time:

// 1. Find changing variables
// 2. Define DP state
// 3. Write all choices
// 4. Build recurrence
// 5. Find base case
// 6. Check pattern family
// 7. Compress state
// 8. Optimize recurrence
// 🎯 EXAMPLE: BURST BALLOONS
// 🧠 Step 1: changing variables

// Range changes → interval

// State:
// dp[i][j]=max coins in interval [i,j]

// 🧠 Step 2: choices

// Choose last balloon k

// Transition:
// dp[i][j]=max
// (dp[i][k−1]+dp[k+1][j]+a
// i−1
// *a

// 💻 Complete C++ Code
#include<bits/stdc++.h>
using namespace std;

int maxCoins(vector<int>& nums){
    int n=nums.size();
    nums.insert(nums.begin(),1);
    nums.push_back(1);

    vector<vector<int>> dp(n+2,vector<int>(n+2,0));

    for(int len=1;len<=n;len++){
        for(int i=1;i+len-1<=n;i++){
            int j=i+len-1;
            for(int k=i;k<=j;k++){
                dp[i][j]=max(dp[i][j],
                    dp[i][k-1]+dp[k+1][j]
                    +nums[i-1]*nums[k]*nums[j+1]);
            }
        }
    }
    return dp[1][n];
}
// 🔥 GOLDEN RULE

// Hard DP is NOT about memorizing.

// It is about asking:

// What changes?
// What choices?
// What family?
// Can optimize?

// That’s all.






// 🔴 1) ADVANCED STRING DP
// ⚡ A) Palindrome Partitioning II ⭐⭐⭐
// 💡 Goal
// Minimum cuts so every substring is palindrome
// 🧠 Math

// Let:
//  is palindrome
// dp[i]=min cuts till i
//𝑑𝑝[𝑖]=min𝑗≤𝑖​(1+𝑑𝑝[𝑗−1]) if 𝑠[𝑗..𝑖] is palindrome
//dp[i]=minj≤i​(1+dp[j−1]) if s[j..i] is palindrome






#include<bits/stdc++.h>
using namespace std;
int minCut(string s){
    int n=s.size();
    vector<int>dp(n);
    vector<vector<bool>>is_palindrome(n,vector<bool>(n,false));
    for(int i=0;i<n;i++){
         dp[i]=i; // max cuts
         for(int j=0;j<=i;j++){
                if(s[j]==s[i] && (i-j<=2 || is_palindrome[j+1][i-1])){
                    is_palindrome[j][i]=true;
                    if(j==0){
                        dp[i]=0;
                    } else {
                        dp[i]=min(dp[i],1+dp[j-1]);
                    }
                }
         }
    }
    return dp[n-1];
}
int main(){
    string s;
    cin>>s;
    cout<<"Minimum cuts for palindrome partitioning: "<<minCut(s)<<endl;//output minimum cuts for palindrome partitioning if s is given as input s="aab"=> output is 1 (partition "aa" and "b")
    return 0;
}




// ⚡ B) Longest Palindromic Subsequence ⭐⭐⭐
// 💡 Recurrence

// dp[i][j]={
// 2+dp[i+1][j−1],si=sj
// max(dp[i+1][j],dp[i][j−1]), otherwise}
// 👉 Length of longest palindromic subsequence in s[i..j]
// 🧠 Algorithm
// State: length of longest palindromic subsequence in s[i..j]
// Base: dp[i][i]=1 (single char palindrome)
// Transition: if s[i]==s[j] → dp[i][j]=2+dp[i+1][j-1] else dp[i][j]=max(dp[i+1][j], dp[i][j-1])
// ❓ Practice
// s="bbbab" → answer?
// Input: s="bbbab"
// Output: 4 (LPS is "bbbb")





#include<bits/stdc++.h>
using namespace std;
int LPS(string s){
    int n=s.size();
    vector<vector<int>>dp(n,vector<int>(n,0));
    for(int i=n-1;i>=0;i--){
        dp[i][i]=1;
        for(int j=i+1;j<n;j++){
            if(s[i]==s[j]){
                dp[i][j]=2+dp[i+1][j-1];
            }
            else{
                dp[i][j]=max(dp[i+1][j],dp[i][j-1]);
            }
        }
    }
    return dp[0][n-1];
}
int main(){
    string s;
    cin>>s;
    cout<<"Length of longest palindromic subsequence: "<<LPS(s)<<endl;//output length of longest palindromic subsequence if s is given as input s="bbbab"=> output is 4 (LPS is "bbbb")
    return 0;
}





// ⚡ C) Distinct Subsequences ⭐⭐⭐
// 💡 Recurrence
// dp[i][j]={
// dp[i−1][j−1]+dp[i−1][j],si=sj
//  if chars match
// dp[i][j]=dp[i−1][j]+dp[i−1][j−1] if chars match
// dp[i][j]=dp[i−1][j] otherwise
// 👉 Count of subsequences of s1[0..i] that equal s2[0..j]
// 🧠 Algorithm
// State: count of subsequences of s1[0..i] that equal s2[0..j]
// Base: dp[0][0]=1 (empty subsequence matches empty string), dp[i][0]=1 (empty string is subsequence of any string), dp[0][j]=0 (non-empty string can't be subsequence of empty string)
// Transition: if s1[i-1]==s2[j-1] → dp[i][j]=dp[i-1][j-1]+dp[i-1][j] else dp[i][j]=dp[i-1][j]
// ❓ Practice
// s1="rabbbit", s2="rabbit" → answer?
// Input: s1="rabbbit", s2="rabbit"
// Output: 3 (subsequences are "rabbbit", "rabbbit", "rabbbit")
// Note: The distinct subsequences of "rabbbit" that equal "rabbit" are "rabbbit", "rabbbit", and "rabbbit". Therefore, the output is 3.






#include<bits/stdc++.h>
using namespace std;
int numDistinct(string s1,string s2){
    int n=s1.size();
    int m=s2.size();
    vector<vector<unsigned long long>>dp(n+1,vector<unsigned long long>(m+1,0));
    for(int i=0;i<=n;i++){
        dp[i][0]=1;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(s1[i-1]==s2[j-1]){
                dp[i][j]=dp[i-1][j-1]+dp[i-1][j];
            }
            else{
                dp[i][j]=dp[i-1][j];
            }
        }
    }
    return dp[n][m];
}
int main(){
    string s1,s2;
    cin>>s1>>s2;
    cout<<"Number of distinct subsequences: "<<numDistinct(s1,s2)<<endl;//output number of distinct subsequences if s1 and s2 are given as input s1="rabbbit", s2="rabbit" => output is 3 (subsequences are "rabbbit", "rabbbit", "rabbbit")
    return 0;
}




// 🔴 2) ADVANCED SUBSEQUENCE DP
// ⚡ Target Sum ⭐⭐⭐
// 💡 Math Transform

// Given +/- signs

// Convert to subset sum:
//s1-s2=target=> s1-s2=target and s1+s2=sum => s1=(target+sum)/2
// Let target be the required sum
// Let sum be total sum of array
// Then the problem reduces to finding the number of subsets with sum (target + sum) / 2.

// Then count subsets.





#include<bits/stdc++.h>
using namespace std;
int countSubsetsWithTargetSum(vector<int>&arr,int target){
    int sum=accumulate(arr.begin(),arr.end(),0);
    if((target+sum)%2!=0 || target>sum){
        return 0;
    }
    int subset_sum=(target+sum)/2;
    int n=arr.size();
    vector<vector<int>>dp(n+1,vector<int>(subset_sum+1));
    for(int i=0;i<=n;i++){
        for(int s=0;s<=subset_sum;s++){
            if(s==0){
                dp[i][s]=1;
            }
            else if(i==0){
                dp[i][s]=0;
            }
            else{
                int not_take=dp[i-1][s];
                int take=0;
                if(s>=arr[i-1]){
                    take=dp[i-1][s-arr[i-1]];
                }
                dp[i][s]=not_take+take;
            }
        }
    }
    return dp[n][subset_sum];
}
int main(){
    int n,target;
    cin>>n>>target;
    vector<int>arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    cout<<"Number of subsets with target sum: "<<countSubsetsWithTargetSum(arr,target)<<endl;//output number of subsets with target sum if arr and target are given as input arr=[1,1,1,1,1] and target=3 => output is 5 (subsets are [1,1,1], [1,1,1], [1,1,1], [1,1,1], [1,1,1])
    return 0;
}




// 🔴 3) TREE DP ⭐⭐⭐
// ⚡ A) Tree Diameter
// 💡 Math

// Height DP
// diameter=max(leftHeight+rightHeight)
// 👉 Diameter of tree
// 🧠 Algorithm
// State: height of subtree rooted at node
// Base: height of null node = 0
// Transition: height[node]=1+max(height[left], height[right]), diameter=max(diameter, height[left]+height[right])
// ❓ Practice
// Tree: [1,2,3,4,5] → answer?
// Input: Tree: [1,2,3,4,5]
// Output: 3 (diameter is path 4→2→1→3 or 5→2→1→3 with length 3)
// Note: The diameter of the tree is the length of the longest path between any two nodes in the tree. In this case, the longest path is either 4→2→1→3 or 5→2→1→3, both of which have a length of 3. Therefore, the output is 3.


#include<bits/stdc++.h>
using namespace std;
struct Node{
    int val;
    Node* left;
    Node* right;
    
};
int diameter=0;
int dfs(Node* root){
    if(!root)  return 0;
    int l=dfs(root->left);
    int r=dfs(root->right);
    diameter=max(diameter,l+r);
    return 1+max(l,r);
}
int main(){
    // Construct the tree [1,2,3,4,5]
    Node* root = new Node{1, nullptr, nullptr};
    root->left = new Node{2, nullptr, nullptr};
    root->right = new Node{3, nullptr, nullptr};
    root->left->left = new Node{4, nullptr, nullptr};
    root->left->right = new Node{5, nullptr, nullptr};

    dfs(root);
    cout<<"Diameter of the tree: "<<diameter<<endl;//output diameter of the tree if tree is given as input tree=[1,2,3,4,5] => output is 3 (diameter is path 4→2→1→3 or 5→2→1→3 with length 3)
    return 0;
}






// ⚡ B) House Robber III
// 💡 State Design

// For every node:

// rob this node
// skip this node
// State: pair<int,int> dp(node) = {max if robbing this node, max if skipping this node}
// Transition:
// if robbing: dp[node].first = node.val + dp[left].second + dp[right].second
// if skipping: dp[node].second = max(dp[left].first, dp[left].second) + max(dp[right].first, dp[right].second)
// 👉 Max amount that can be robbed from subtree rooted at node
// 🧠 Algorithm
// State: pair<int,int> dp(node) = {max if robbing this node, max if skipping this node}
// Base: dp[null]={0,0} (no money from null node)
// Transition: if robbing → dp[node].first = node.val + dp[left].second + dp[right].second else dp[node].second = max(dp[left].first, dp[left].second) + max(dp[right].first, dp[right].second)
// ❓ Practice


// Tree: [3,2,3,null,3,null,1] → answer?
// Input: Tree: [3,2,3,null,3,null,1]
// Output: 7 (rob nodes with values 3, 3, and 1 for total 3+3+1=7)
// Note: The maximum amount that can be robbed from the tree is 7 by robbing the nodes with values 3, 3, and 1. The node with value 2 cannot be robbed because it is adjacent to the node with value 3. Therefore, the output is 7.


#include<bits/stdc++.h>
using namespace std;
struct RobNode{
    int val;
    RobNode* left;
    RobNode* right;
    
};
pair<int,int>dfsRob(RobNode* root){
    if(!root) return {0,0};
    auto left=dfsRob(root->left);
    auto right=dfsRob(root->right);
    int rob=root->val+left.second+right.second;
    int skip=max(left.first,left.second)+max(right.first,right.second);
    return {rob, skip};
}
int main(){
    // Construct the tree [3,2,3,null,3,null,1]
    RobNode* root = new RobNode{3, nullptr, nullptr};
    root->left = new RobNode{2, nullptr, nullptr};
    root->right = new RobNode{3, nullptr, nullptr};
    root->left->right = new RobNode{3, nullptr, nullptr};
    root->right->right = new RobNode{1, nullptr, nullptr};

    auto result=dfsRob(root);
    cout<<"Maximum amount that can be robbed: "<<max(result.first,result.second)<<endl;//output maximum amount that can be robbed if tree is given as input tree=[3,2,3,null,3,null,1] => output is 7 (rob nodes with values 3, 3, and 1 for total 3+3+1=7)
    return 0;
}




// 🔴 4) DAG DP ⭐⭐⭐
// 💡 Pattern

// Topological order + DP
// 👉 Longest path in DAG
// dp[v]=max(dp[v],1+dp[u]) for all u→v
// 🧠 Algorithm
// State: longest path to reach node v
// Base: dp[v]=0 for all v (no path to any node)
// Transition: dp[v]=max(dp[v],1+dp[u]) for all u→v
// ❓ Practice
// DAG: [[1,2],[2,3],[1,3]] → answer?
// Input: DAG: [[1,2],[2,3],[1,3]]
// Output: 2 (longest path is 1→2→3 or 1→3 with length 2)
// Note: The longest path in the DAG is 2 by following the path 1→2→3 or 1→3. Both paths have a length of 2. Therefore, the output is 2.



#include<bits/stdc++.h>
using namespace std;
int longestPathDAG(int n,vector<vector<int>>&adj){
    vector<int>indegree(n,0);
    for(int i=0;i<n;i++){
        for(int v:adj[i]){
            indegree[v]++;
        }

    }
    queue<int>q;
    for(int i=0;i<n;i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    vector<int>dp(n,0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int v:adj[u]){
            dp[v]=max(dp[v],1+dp[u]);
            indegree[v]--;
            if(indegree[v]==0){
                q.push(v);
            }
        }
    }
    return *max_element(dp.begin(), dp.end());
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
    }
    cout<<"Longest path in DAG: "<<longestPathDAG(n,adj)<<endl;//output longest path in DAG if DAG is given as input DAG=[[1,2],[2,3],[1,3]] and n is 4 => output is 2 (longest path is 1→2→3 or 1→3 with length 2)
    return 0;
}




// 🔴 5) BITMASK DP ⭐⭐⭐
// ⚡ Traveling Salesman Problem
// 💡 State
// dp[mask][u]=min cost to visit mask ending at u
// Transition
// dp[mask][u]=min dp[mask^(1<<u)][v]+cost[v][u] for all v in mask
// 👉 Minimum cost to visit all cities and return to start
// 🧠 Algorithm
// State: dp[mask][u]=min cost to visit mask ending at u
// Base: dp[1<<0][0]=0 (start at city 0 with cost 0)
// Transition: dp[mask][u]=min dp[mask^(1<<u)][v]+cost[v][u] for all v in mask
// ❓ Practice
// Cost matrix: [[0,10,15,20],[10,0,35,25],[15,35,0,30],[20,25,30,0]] → answer?
// Input: Cost matrix: [[0,10,15,20],[10,0,35,25],[15,35,0,30],[20,25,30,0]]
// Output: 80 (optimal tour is 0→1→3→2→0 with cost 10+25+30+15=80)
// Note: The optimal tour that visits all cities and returns to the starting city is 0→1→3→2→0 with a total cost of 10+25+30+15=80. Therefore, the output is 80.




#include<bits/stdc++.h>
using namespace std;
int tsp(vector<vector<int>>&dist){
    int n=dist.size();
    int N=1<<n;
    vector<vector<int>>dp(N,vector<int>(n,1e9));
    dp[1][0]=0;
    for(int mask=1;mask<N;mask++){
        for(int u=0;u<n;u++){
            if(mask&(1<<u)){
                for(int v=0;v<n;v++){
                    if(mask&(1<<v) && v!=u){
                        dp[mask][u]=min(dp[mask][u],dp[mask^(1<<u)][v]+dist[v][u]);
                    }
                }
            }
        }
    }
  int ans=1e9;
    for(int u=1;u<n;u++){
        ans=min(ans,dp[N-1][u]+dist[u][0]);
    }
    return ans;
  
}
int main(){
    int n;
    cin>>n;
    vector<vector<int>>dist(n,vector<int>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>dist[i][j];
        }
    }
    cout<<"minimum cost of tsp tour: "<<tsp(dist)<<endl;//output minimum cost of tsp tour if cost matrix is given as input cost matrix=[[0,10,15,20],[10,0,35,25],[15,35,0,30],[20,25,30,0]] and n is 4 => output is 80 (optimal tour is 0→1→3→2→0 with cost 10+25+30+15=80)
    return 0;
}




// 🔴 6) INTERVAL DP ⭐⭐⭐
// ⚡ Matrix Chain Multiplication
// 💡 Recurrence
// dp[i][j]=min(k=i..j−1)(dp[i][k]+dp[k+1][j]+ai-1*ak*aj)
// 👉 Minimum cost to multiply matrices from i to j
// 🧠 Algorithm
// State: minimum cost to multiply matrices from i to j
// Base: dp[i][i]=0 (cost to multiply one matrix is 0)
// Transition: dp[i][j]=min(k=i..j−1)(dp[i][k]+dp[k+1][j]+ai-1*ak*aj)
// ❓ Practice
// Dimensions: [10,20,30,40] → answer?
// Input: Dimensions: [10,20,30,40]
// Output: 18000 (optimal parenthesization is ((A1A2)A3) with cost 10*20*30 + 10*30*40 = 6000 + 12000 = 18000)
// Note: The optimal parenthesization for multiplying the matrices with dimensions [10,20,30,40] is ((A1A2)A3) with a total cost of 10*20*30 + 10*30*40 = 6000 + 12000 = 18000. Therefore, the output is 18000.




#include<bits/stdc++.h>
using namespace std;
int matrixChainMultiplication(vector<int>&dims){
    int n=dims.size();
    vector<vector<int>>dp(n,vector<int>(n,0));
    for(int len=2;len<n;len++){
        for(int i=1;i+len-1<n;i++){
            int j=i+len-1;
            dp[i][j]=1e9;
            for(int k=i;k<j;k++){
                dp[i][j]=min(dp[i][j],dp[i][k]+dp[k+1][j]+dims[i-1]*dims[k]*dims[j]);
            }
        }
    }
    return dp[1][n-1];
}
int main(){
    int n;
    cin>>n;
    vector<int>dims(n);
    for(int i=0;i<n;i++){
        cin>>dims[i];
    }
    cout<<"Minimum cost of matrix chain multiplication: "<<matrixChainMultiplication(dims)<<endl;//output minimum cost of matrix chain multiplication if dimensions are given as input dimensions=[10,20,30,40] and n is 4 => output is 18000 (optimal parenthesization is ((A1A2)A3) with cost 10*20*30 + 10*30*40 = 6000 + 12000 = 18000)
    return 0;
}



// 🔴 7) DP + BINARY SEARCH ⭐⭐⭐

// Used in:

// weighted interval scheduling
// LIS O(n log n)
// 💻 LIS Optimized


#include<bits/stdc++.h>
using namespace std;
int lis(vector<int>&arr){
    vector<int>sub;
    for(int x:arr){
        auto it=lower_bound(sub.begin(),sub.end(),x);
        if(it==sub.end()){
            sub.push_back(x);
        }
        else{
            *it=x;
        }
    }
    return sub.size();
}
int main(){
    int n;
    cin>>n;
    vector<int>arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    cout<<"Length of longest increasing subsequence: "<<lis(arr)<<endl;//output length of longest increasing subsequence if arr is given as input arr=[10,9,2,5,3,7,101,18] and n is 8=> output is 4 (LIS is [2,3,7,101])
    return 0;
}



// 🔴 8) GAME THEORY DP
// ⚡ Minimax DP
// 💡 Recurrence
// dp[l][r]=max(al−dp[l+1][r], ar−dp[l][r−1])
// 👉 Max score difference for player starting first in range [l,r]
// 🧠 Algorithm
// State: max score difference for player starting first in range [l,r]
// Base: dp[i][i]=arr[i] (only one element left, take it)
// Transition: dp[l][r]=max(arr[l]-dp[l+1][r], arr[r]-dp[l][r-1])
// ❓ Practice



#include<bits/stdc++.h>
using namespace std;
int stoneGame(vector<int>&arr){
    int n=arr.size();
    vector<vector<int>>dp(n,vector<int>(n));
    for(int i=0;i<n;i++){
        dp[i][i]=arr[i];
    }
    for(int len=2;len<=n;len++){
        for(int i=0;i+len-1<n;i++){
            int j=i+len-1;
            dp[i][j]=max(arr[i]-dp[i+1][j], arr[j]-dp[i][j-1]);
        }
    }
    return dp[0][n-1];
}
int main(){
    int n;
    cin>>n;
    vector<int>arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    cout<<"Maximum score difference for player starting first: "<<stoneGame(arr)<<endl;//output maximum score difference for player starting first if arr is given as input arr=[5,3,4,5] and n is 4 => output is 2 (player 1 can take 5, then player 2 takes 5, then player 1 takes 4, then player 2 takes 3. Player 1 score = 5+4=9, Player 2 score = 5+3=8, difference = 9-8=1)
    return 0;
}
