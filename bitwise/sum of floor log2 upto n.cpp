long long sum_floor_log2(long long n){
    long long ans=0;
    long long power=1;
    long long k=0;
    while((power<<1LL)<=n){
        ans=(ans+k%MOD*power%MOD)%MOD;
        power<<=1LL;
        k++;
    }
    long long cnt=(n-power+1)%MOD;
    ans=(ans+k%MOD*cnt%MOD)%MOD;
    return ans;
}

