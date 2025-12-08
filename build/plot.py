import matplotlib.pyplot as plt
import pandas as pd

# Load the combined training data we created
data = pd.read_csv("GradedZ_Training_Dataset.csv")

# Filter for Electrons only (Particle_Type = 1)
electrons = data[data["Particle_Type"] == 1]

# Group by Initial Energy and calculate mean Flux
summary = electrons.groupby("Initial_Energy_MeV")["Flux_cm2"].mean().reset_index()

# Plotting
plt.figure(figsize=(10, 6))
plt.plot(summary["Initial_Energy_MeV"], summary["Flux_cm2"], marker='o', linestyle='-', color='b', linewidth=2, markersize=8)

plt.title("Shield Failure Analysis: Flux vs. Incident Energy", fontsize=14)
plt.xlabel("Incident Electron Energy (MeV)", fontsize=12)
plt.ylabel("Mean Particle Flux Behind Shield ($cm^{-2}$)", fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)

plt.show()