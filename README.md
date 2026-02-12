# mini search engine
*mini search engine using tf & idf*

## Overview

This is a simple C++ based Mini Search Engine that ranks documents using the TF-IDF (Term Frequency – Inverse Document Frequency) algorithm.

The program:
- Reads multiple text files
- Builds an inverted index
- Computes TF (Term Frequency)
- Computes IDF (Inverse Document Frequency)
- Ranks documents based on a user search query

## Features

- Tokenization (removes punctuation and converts text to lowercase)
- Term Frequency calculation per document
- Inverse Document Frequency calculation
- TF-IDF scoring
- Document ranking using custom sorting (lambda function)
- Multi-document search support

## Concepts Used

- C++ STL
  - vector
  - map
  - pair
  - sort
- File handling (ifstream)
- Lambda functions
- Logarithmic scoring
- Inverted Index data structure
- Basic Information Retrieval concepts

## Porject Structure

mini-search-engine/
│
├── maincode.cpp          # Main source code (contains tokenization, TF-IDF logic, search, and ranking)
├── doc1.txt          # Sample document 1
├── doc2.txt          # Sample document 2
├── doc3.txt          # Sample document 3
├── README.md         # Project documentation

## Author

Ansheeka Bhardwaj
Second year CSE undergrad