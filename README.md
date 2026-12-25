# Search Engine

A C++ search engine that uses an inverted index to efficiently retrieve web pages based on user search queries.

## Features

- Indexes 85 web pages containing 7,032 unique terms.
- Maps individual keywords to their corresponding web pages.
- Processes search queries using an inverted index.
- Optimizes index construction by reducing insertion operations by 47%.
- Includes unit tests using GoogleTest.

## Technologies

- C++
- Standard Template Library (STL)
- Inverted Index
- File I/O
- GoogleTest

## How It Works

The search engine processes web pages, extracts individual terms,
and builds an inverted index that associates each term with the
pages where it appears.

Instead of scanning every document for each search, the engine
retrieves matching pages directly from the index.

### Example

| Keyword | Matching Documents |
|---------|-------------------|
| software | Page 1, Page 3 |
| engineering | Page 1, Page 2 |
| database | Page 2, Page 3 |

A search for `software` returns Page 1 and Page 3.

## Performance

| Metric | Result |
|--------|--------|
| Web pages indexed | 85 |
| Unique terms indexed | 7,032 |
| Reduction in insertion operations | 47% |

## Testing

Unit tests were implemented using GoogleTest to validate
search engine functionality and ensure correctness.
