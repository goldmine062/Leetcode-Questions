class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        int n = nums.size();
        int k = __lg(n) + 1;

        vector<vector<int>> a(k, vector<int>(n));
        vector<vector<int>> g(k, vector<int>(n));

        a[0] = g[0] = nums;

        for(int j = 1; j < k; j++){
            for(int i = 0; i + (1 << j) <= n; i++){
                a[j][i] = a[j-1][i] & a[j-1][i + (1 << (j-1))];
                g[j][i] = __gcd(g[j-1][i], g[j-1][i + (1 << (j-1))]);
            }
        }

        auto getAnd = [&](int l, int r){
            int j = __lg(r-l+1);
            return a[j][l] & a[j][r-(1 << j)+1];
        };

        auto getGcd = [&](int l, int r){
            int j = __lg(r-l+1);
            return __gcd(g[j][l], g[j][r-(1 << j)+1]);
        };

        long long ans = 0;

        for(int i = 0; i < n; i++){
            int j = i;

            while(j < n){
                int val = getAnd(i, j);

                if(val == 0) break;
                int l = j, r = n-1, end = j;

                while(l <= r){
                    int mid = (l+r)/2;

                    if(getAnd(i, mid) == val){
                        end = mid;
                        l = mid+1;
                    }
                    else r = mid-1;
                }

                l = j, r = end;
                int first = end+1;

                while(l <= r){
                    int mid = (l+r)/2;

                    if(getGcd(i, mid) <= val){
                        first = mid;
                        r = mid-1;
                    }
                    else l = mid+1;
                }
                l = j, r = end;
                int last = j-1;

                while(l <= r){
                    int mid = (l+r)/2;

                    if(getGcd(i, mid) >= val){
                        last = mid;
                        l = mid+1;
                    }
                    else r = mid-1;
                }

                ans += max(0, last-first+1);

                j = end+1;
            }
        }

        return ans;
    }
};