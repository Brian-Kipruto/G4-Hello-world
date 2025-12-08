import pandas as pd
import numpy as np


files = {
    "10MeV": "Data_10MeV_nt_Scoring.csv",
    "50MeV": "Data_50MeV_nt_Scoring.csv",
    "100MeV": "Data_100MeV_nt_Scoring.csv",
    "Proton": "Data_Proton_100MeV_nt_Scoring.csv"
}


all_dataframes = [] #empty list initialization to hold data frames

print("Processing files...")

# --- for 10 MeV Electrons ---
try:
    df = pd.read_csv(files["10MeV"], comment='#', names=["Energy_Deposited_MeV", "Flux_cm2"])
    
    df["Initial_Energy_MeV"] = 10.0
    df["Particle_Type"] = 1  # Labels for ml. Setting electrons to 1 and protons to 2
    all_dataframes.append(df)
    print(f"Loaded {len(df)} events from 10 MeV Electrons")
except FileNotFoundError:
    print(f"Warning: {files['10MeV']} not found.")

# --- for 50 MeV Electrons ---
try:
    df = pd.read_csv(files["50MeV"], comment='#', names=["Energy_Deposited_MeV", "Flux_cm2"])
    df["Initial_Energy_MeV"] = 50.0
    df["Particle_Type"] = 1
    all_dataframes.append(df)
    print(f"Loaded {len(df)} events from 50 MeV Electrons")
except FileNotFoundError:
    print(f"Warning: {files['50MeV']} not found.")

# --- 100 MeV Electrons ---
try:
    df = pd.read_csv(files["100MeV"], comment='#', names=["Energy_Deposited_MeV", "Flux_cm2"])
    df["Initial_Energy_MeV"] = 100.0
    df["Particle_Type"] = 1
    all_dataframes.append(df)
    print(f"Loaded {len(df)} events from 100 MeV Electrons")
except FileNotFoundError:
    print(f"Warning: {files['100MeV']} not found.")

# --- 100 MeV Protons ---
try:
    df = pd.read_csv(files["Proton"], comment='#', names=["Energy_Deposited_MeV", "Flux_cm2"])
    df["Initial_Energy_MeV"] = 100.0
    df["Particle_Type"] = 2  
    all_dataframes.append(df)
    print(f"Loaded {len(df)} events from 100 MeV Protons")
except FileNotFoundError:
    print(f"Warning: {files['Proton']} not found.")


# ---This part combines and shuffles ---
if all_dataframes:

    final_dataset = pd.concat(all_dataframes) # stacking them all on top of one another
    
    # Shuffle the rows (random_state ensures you get the same shuffle every time)
    final_dataset = final_dataset.sample(frac=1, random_state=42).reset_index(drop=True)
    
    # 5. Save to File
    output_filename = "GradedZ_Training_Dataset.csv"
    final_dataset.to_csv(output_filename, index=False)
    
    print(f"\nSuccess! Created {output_filename}")
    print(f"Total Rows: {len(final_dataset)}")
    print("\nFirst 5 rows:")
    print(final_dataset.head())
else:
    print("Error: No data loaded.")