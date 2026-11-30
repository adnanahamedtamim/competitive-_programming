// accumulate values from its supermaks
for (ll i = 0; i < k; i++) {
        for (ll mask = 0; mask < nn; mask++) {
            if (!(mask& (1LL << i))) {
                cnt[mask] += cnt[mask^(1LL << i)];
            }
        }
    }

// accumulate values from its submasks
for (ll i = 0; i < k; i++) {
        for (ll mask = 0; mask < nn; mask++) {
            if ((mask& (1LL << i))) {
                cnt[mask] += cnt[mask^(1LL << i)];
            }
        }
    }
