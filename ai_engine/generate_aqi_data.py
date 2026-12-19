import numpy as np
import pandas as pd

def generate_dataset(n_samples=2000, seed=42):
    rng = np.random.default_rng(seed)
    n_good = int(n_samples * 0.45)
    n_mod  = int(n_samples * 0.25)
    n_poor = int(n_samples * 0.18)
    n_haz  = n_samples - n_good - n_mod - n_poor

    def make_cls(count, pm_mu, pm_sd, air_mu, air_sd, co_mu, co_sd, t_mu, t_sd, label):
        return pd.DataFrame({
            "pm25_ugm3": np.clip(rng.normal(pm_mu, pm_sd, count), 0.0, 400.0).round(1),
            "mq135_adc": np.clip(rng.normal(air_mu, air_sd, count), 200, 4095).astype(int),
            "co_adc": np.clip(rng.normal(co_mu, co_sd, count), 200, 4095).astype(int),
            "temp_c": np.clip(rng.normal(t_mu, t_sd, count), 15.0, 55.0).round(1),
            "label": label
        })

    df = pd.concat([
        make_cls(n_good, 14.0, 6.0, 800, 220, 600, 180, 26.0, 3.0, 0),
        make_cls(n_mod,  48.0, 12.0, 1750, 300, 1250, 250, 30.0, 3.5, 1),
        make_cls(n_poor, 98.0, 18.0, 2550, 350, 1950, 320, 33.0, 4.0, 2),
        make_cls(n_haz,  210.0, 45.0, 3400, 350, 2900, 450, 37.0, 4.5, 3),
    ], ignore_index=True)
    return df.sample(frac=1.0, random_state=seed).reset_index(drop=True)

if __name__ == "__main__":
    df = generate_dataset()
    df.to_csv("ai_engine/aqi_dataset.csv", index=False)
    print(f"Saved {len(df)} samples to ai_engine/aqi_dataset.csv")
    print(df["label"].value_counts().sort_index())
