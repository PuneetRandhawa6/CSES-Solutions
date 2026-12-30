#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll solve(int ind,int low,int high,int l ,int r,vector<ll>&sg){
    if(high < l || low > r) return LLONG_MAX;
    if(low >= l && high <= r) return sg[ind];

    int mid = low + (high - low)/2;
    ll lmin = solve(2*ind + 1,low,mid,l,r,sg);
    ll rmin = solve(2*ind + 2,mid + 1,high,l, r,sg);
    return min(lmin,rmin);
}

void build(int ind,int l,int r,vector<ll>&sg,vector<ll>&a){
    if(l == r){
        sg[ind] = a[l];
        return;
    }

    int mid = l + (r-l)/2;
    build(2*ind + 1,l, mid,sg,a);
    build(2*ind + 2,mid + 1 , r,sg,a);
    sg[ind] = min(sg[2*ind+1],sg[2*ind + 2]);
}

int main(){
    int n, q;
    cin >> n >> q;
    vector<ll>a(n);
    vector<ll>sg(4*n);
    for(int i = 0;i < n;i++){
        cin >> a[i];
    }

    build(0,0,n-1,sg,a);

    while(q--){
        int l, r;
        cin >> l >> r;
        cout << solve(0,0,n-1,l-1,r-1,sg) << endl;
    }

    return 0;
}