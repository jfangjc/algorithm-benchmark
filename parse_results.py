import csv
import glob
import json
import os


def json_to_csv(dir):
    # Find any 'result*.json' files, finds the "benchmarks" key in each,
    # and converts that key's array of data into CSV
    pattern = os.path.join(dir, "**", "result*.json")
    sources = glob.glob(pattern, recursive=True)

    if not sources:
        print(f"No files found matching '{pattern}'")
        return

    print(f"Found {len(sources)} file(s) to process.")

    for file in sources:
        target = os.path.splitext(file)[0] + ".csv"

        try:
            with open(file, "r", encoding="utf-8") as f_json:
                data = json.load(f_json)

            if "benchmarks" not in data:
                print(f'Skipping {file}: "benchmarks" key not found.')
                continue

            data_write = data["benchmarks"]

            # Check if "benchmarks" contain an array
            if not isinstance(data_write, list):
                print(f'Skipping {file}: "benchmarks" key does not contain a list.')
                continue

            # Check if the array is invalid
            if not data_write or not isinstance(data_write[0], dict):
                print(f'Skipping {file}: "benchmarks" does not contain an valid array.')
                continue

            # Open the CSV file to write
            with open(target, "w", newline="", encoding="utf-8") as f_csv:
                # Get headers from the first item in the benchmark list
                headers = data_write[0].keys()
                writer = csv.DictWriter(f_csv, fieldnames=headers)
                writer.writeheader()
                writer.writerows(data_write)

            print(f"Successfully converted {file} -> {target}")

        except json.JSONDecodeError:
            print(f"Error: Could not decode JSON from {file}. Skipping.")
        except Exception as e:
            print(f"An error occurred while parsing {file}: {e}. Skipping.")

    print("\nConversion complete.")


if __name__ == "__main__":
    json_to_csv(".")
