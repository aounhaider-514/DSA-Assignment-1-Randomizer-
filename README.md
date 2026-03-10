# DSA-Assignment-1-Randomizer-
A simple C++ program that generates random integer samples and saves them into separate text files. The user can control the sample size, number of files, value range, and random seed, and the program automatically creates the output directory if needed.

## Features

- Generates `m` samples
- Each sample contains `n` random integers
- Numbers range from `0` to `k-1`
- Uses a user-provided random seed
- Automatically creates the target directory if it does not exist
- Works on Windows and Linux

## Inputs

The program asks the user for:

- `n` – number of integers per sample
- `m` – number of samples to generate
- `k` – maximum range value (numbers generated between `0` and `k-1`)
- `seed` – random seed for reproducibility
- `target directory` – folder where files will be saved

## Output

The program creates files like:
sample_1.txt
sample_2.txt etc
