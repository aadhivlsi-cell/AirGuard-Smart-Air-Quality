import numpy as np
import pandas as pd
from sklearn.linear_model import LogisticRegression

def main():
    df = pd.read_csv("ai_engine/aqi_dataset.csv")
    X = np.column_stack([
        df["pm25_ugm3"] / 200.0,
        df["mq135_adc"] / 4095.0,
        df["co_adc"] / 4095.0,
        df["temp_c"] / 50.0,
    ])
    y = (df["label"] >= 2).astype(int)
    model = LogisticRegression()
    model.fit(X, y)
    w = model.coef_[0]
    b = model.intercept_[0]
    print("Update firmware/config.h with:")
    print(f"const float W_PM25  = {w[0]:.4f}f;")
    print(f"const float W_MQ135 = {w[1]:.4f}f;")
    print(f"const float W_CO    = {w[2]:.4f}f;")
    print(f"const float W_TEMP  = {w[3]:.4f}f;")
    print(f"const float BIAS    = {b:.4f}f;")

if __name__ == "__main__":
    main()
