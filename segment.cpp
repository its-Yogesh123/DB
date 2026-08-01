#include <iostream>
using namespace std;


//  
/*
Segment Tree - 
    Balanced Binary Tree
*/

void buildSegmentTree(int arr[], int segTree[], int low, int high, int pos){
    if(low == high){
        segTree[pos] = arr[low];
        return;
    }
    int mid = low + (high-low)/2;
    buildSegmentTree(arr, segTree, low, mid, 2*pos + 1);
    buildSegmentTree(arr, segTree, mid + 1, high, 2*pos + 2);
    segTree[pos] = segTree[2*pos + 1] + segTree[2*pos + 2];
}

void updateTree(int idx,int val,int l,int r,int pos,vector<int>& segTree){
    if(l ==r){
        segTree[pos] = val;
        return;
    }
    int mid = l + (r-l)/2;
    if(idx <= mid){
        updateTree(idx, val, l, mid, 2*pos + 1);
    } else {
        updateTree(idx, val, mid + 1, r, 2*pos + 2);
    }
    segTree[pos] = segTree[2*pos + 1] + segTree[2*pos + 2];
}
int sum(int low,int high,int l,int r,int pos,vector<int>& segTree){
    if(l >= low && r<= high)return 1;
    else if(l > high || r < low)return 0;
    int mid = l + (r-l)/2;
    return sum(low,high,l,mid,2*pos+1,segTree) + sum(low,high,mid+1,r,2*pos+2,segTree);
}
/*
Range Update -> n logn (using pointwise update)
Range Update -> logn (using lazy propagation)
    build another lazy array to store the updates and apply them when needed
*/
// --  General Format to solve using seg Tree
void build(int l,int r,int pos,int tree[]){
        if(l == r){
            tree[pos] = l;
            return;
        }
        int mid = l + (r-l)/2;
        build(l,mid,2*pos+1,tree);
        build(mid+1,r,2*pos+2,tree);
        tree[pos] = max(tree[2*pos+1],tree[2*pos+2]);
    }
    void propagate(int l,int r,int pos,int tree[],int lazy[]){
        if(lazy[pos] == 0)return;
        tree[pos] -= lazy[pos];
        if(l != r){
            lazy[2*pos+1] += lazy[pos];
            lazy[2*pos+2] += lazy[pos];
        }
        lazy[pos]=0;
    }
    int get(int idx,int l,int r,int pos,int tree[],int lazy[]){
        // 
        propagate(l,r,pos,tree,lazy);
        if(l == r){
            return tree[pos];
        }
        int mid = l + (r-l)/2;
        if(idx <= mid) return get(idx,l,mid,2*pos+1,tree,lazy);
        return get(idx,mid+1,r,2*pos+2,tree,lazy);
    }
    void update(int val,int low,int high,int l,int r,int pos,int tree[],int lazy[]){
        propagate(l,r,pos,tree,lazy);
        if( l > high || r < low)return;
        if( l >= low && r <= high){
            lazy[pos] += val;
            propagate(l,r,pos,tree,lazy);
            return;
        }
        int mid = l + (r-l)/2;
        update(val,low,high,l,mid,2*pos+1,tree,lazy);
        update(val,low,high,mid+1,r,2*pos+2,tree,lazy);
        // 
        tree[pos] = max(tree[2*pos+1],tree[2*pos+2]);
    }
    bool query(int num,int low,int high,int l,int r,int pos,int tree[],int lazy[]){
        propagate(l,r,pos,tree,lazy);
        if(l > high || r < low || tree[pos] < num)return false;
        if(l >= low && r <= high)return  tree[pos] >= num;
        int mid = l + (r-l)/2;
        bool left = query(num,low,high,l,mid,2*pos+1,tree,lazy);
        if(left)return left;
        return query(num,low,high,mid+1,r,2*pos+2,tree,lazy);
    }

// -------------------- 🔴🔴🔴🔴

/*

Questions Type
1. Range Maximum/Minimum Index Query 
    - Have to find the index of the maximum/minimum element in a given range
    - LC 2940 

2. LeftMost Common in 2 arrays (used in 2179)
    - Given 2 arrays, find the leftmost common element in both arrays

3. Min-max range query
    - Given a range, find the minimum and maximum element in that range
    - LC Longest Balanced Subarray 2
*/




