# IEMCT AI&D Task: Linear Regression on Global Air Pollution Dataset

## Objective
Implement Univariate and Multivariate Linear Regression using both Scikit-learn and a from-scratch implementation, compare results, and evaluate with MAE, MSE, RMSE, MAPE, and R².

## Dataset
- **Source:** Global Air Pollution Dataset (Kaggle)
- **Rows (initial):** ~23,462
- **Target:** `AQI Value`
- **Numeric predictors:** `CO AQI Value`, `Ozone AQI Value`, `NO2 AQI Value`, `PM2.5 AQI Value`

## Preprocessing / EDA
- Missing values existed only in categorical columns (`Country`: 427, `City`: 1).
- Since regression uses only numeric AQI columns, categorical identifiers were dropped without one hot encoding as everyone was unique city.
- Exact duplicate numeric rows: **6,363** removed. Final numeric dataset shape: **(17,099, 5)**.
- Skewness: AQI is right-skewed (median(50%) ≈ 55, mean ≈ 77) with high-end pollution spikes. Outliers were retained as real events, not data errors.
- **Dominant pollutant observation:** In most rows, `AQI Value == PM2.5 AQI Value` because PM2.5 is the dominant pollutant defining overall AQI. This causes target dominance/leakage in univariate regression if trained naively.

## Univariate Regression (PM2.5 AQI Value → AQI Value)
### Balanced Training Strategy
- Train/test split: 80/20, `random_state=42`.
- In training data, equal rows (`AQI == PM2.5`) vastly outnumbered unequal rows (13,679 vs 3,420).
- Equal training rows were undersampled to match the unequal count (3,420), creating a **balanced training set of 6,840 rows**.
- Test set was kept in its natural, unbalanced distribution.

### Results (Balanced Univariate)
| Metric | From Scratch | Scikit-learn |
|---|---|---|
| R² | 0.9561 | 0.9561 |
| MAE | 10.381 | 10.381 |
| MSE | 159.95 | 159.95 |
| RMSE | 12.647 | 12.647 |
| MAPE | 0.1571 | 0.1571 |

Both implementations produced identical metrics, validating the manual normal-equation implementation.

## Multivariate Regression
Features: `CO AQI Value`, `Ozone AQI Value`, `NO2 AQI Value`, `PM2.5 AQI Value` → Target: `AQI Value`.  
Split: 80/20 on full cleaned numeric dataset.

| Metric | From Scratch | Scikit-learn |
|---|---|---|
| R² | 0.9719 | 0.9774 |
| MAE | 5.142 | 5.015 |
| RMSE | 10.122 | 9.095 |
| MAPE | 0.0765 | 0.0770 |

**Observation:** Multivariate regression improves fit substantially over univariate (R² 0.972–0.977 vs 0.956; RMSE ~9–10 vs 12.65). The slight difference between scratch and sklearn is due to numerical stability: manual Gaussian elimination vs sklearn's SVD-based least-squares solver.

## Conclusion
- Scikit-learn and from-scratch univariate results match exactly.
- Multivariate regression is clearly better than univariate because AQI is defined as the maximum of pollutant sub-indices, so multiple pollutants are needed to model it properly.
- Naive univariate training on PM2.5 alone would overfit/leak due to the dominant equality relationship; balancing the training set exposed the true general relationship.
