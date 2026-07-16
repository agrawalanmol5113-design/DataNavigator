import pandas as pd
import json

def preprocess_real_estate_data(csv_path, output_json_path):
    print("Loading Kaggle dataset...")
    df = pd.read_csv(csv_path)

    # 1. Clean the Data
    # Drop rows where the crucial description column is missing
    df = df.dropna(subset=['Description']) 
    
    # 2. Text Normalization 
    # Create a dedicated search column: lowercase and strip punctuation 
    # to make the C++ engine's parsing highly efficient
    df['Searchable_Text'] = df['Description'].astype(str).str.lower().str.replace(r'[^\w\s]', '', regex=True)

    # 3. Export to JSON (Optimized for C++)
    print(f"Exporting {len(df)} clean records to JSON...")
    
    # Orient='records' creates a list of dictionaries, perfect for C++ parsing
    df.to_json(output_json_path, orient='records', indent=2)
    print("Pipeline complete!")

if __name__ == "__main__":
    # Ensure your Kaggle CSV is named correctly in your folder!
    preprocess_real_estate_data("data/house_price.csv", "data/clean_listings.json")

