# CS210_Final_Project
A C++ network security analyzer and firewall simulator using Wireshark packet data and fundamental data structures.

# Network Security Analyzer

## Project Description

The Network Security Analyzer is a C++17 application that analyzes network traffic exported from Wireshark in CSV format. The program uses multiple data structures and algorithms to organize network packets, identify communication patterns, search network addresses, detect potentially suspicious activity, and simulate firewall rules.

This project was developed for the CS 210 final project to demonstrate the practical application of data structures and algorithms within cybersecurity.

## Project Objectives

- Analyze and organize captured network traffic.
- Demonstrate meaningful implementation of multiple data structures.
- Implement efficient searching and sorting algorithms.
- Identify communication relationships between network endpoints.
- Identify potentially suspicious network activity using predefined thresholds.
- Simulate firewall rules without modifying actual network traffic.
- Demonstrate error handling and testing.

## Project Files

- `network_analyzer.cpp` - Complete C++17 source code.
- `network_traffic_sample.csv` - Sample network traffic used for testing.
- `test_output.txt` - Console output from application testing.
- `README.md` - Project documentation.

## Requirements

- C++17-compatible compiler
- Command Prompt or terminal
- CSV file containing network traffic
- Wireshark (optional, for capturing additional network traffic)

No external C++ libraries are required.

## Build Instructions

Open Command Prompt and navigate to the directory containing the source code.

Compile the program using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic network_analyzer.cpp -o analyzer.exe
```

Successful compilation should produce an executable named `analyzer.exe`.

## Usage Instructions

Run the application using:

```bash
analyzer.exe network_traffic_sample.csv
```

The program will load the CSV file, validate the packet records, populate the data structures, and display an interactive menu.

A different CSV file can be analyzed by replacing the filename in the command.

If no filename is provided, the application attempts to open `network_traffic.csv`.

## Program Features

1. Summary - Displays the total number of packets, total bytes, unique endpoints, and protocol frequencies.
2. All packets - Displays all valid packet records in their original order.
3. Recent packets - Displays up to ten of the most recent packets.
4. Search address - Searches for an address and displays its traffic statistics.
5. Packet length tree - Displays packet lengths and their frequencies in ascending order.
6. Communication graph - Displays directed communication relationships between endpoints.
7. Traffic alerts - Identifies addresses that meet predefined traffic thresholds.
8. Add simulated block rule - Adds an address to the firewall block list.
9. Remove block rule - Removes an address from the firewall block list.
10. Firewall simulation - Determines which stored packets would be blocked or allowed.
11. Sort packets by length - Sorts and displays packets in ascending order of length.
0. Exit - Terminates the application.

## Data Structures Used

### Linked List

A linked list stores valid packet records in their original capture order. It allows packets to be appended efficiently and traversed sequentially.

### Queue

A queue processes packets using the first-in, first-out principle. Packets are processed in the same order in which they were loaded.

### Stack

A stack stores processed packets using the last-in, first-out principle. This allows the most recent packets to be displayed first.

### Hash Table

Hash tables store address statistics, protocol frequencies, CSV column positions, and communication graph vertices. Address searches use hash table lookups rather than scanning every packet.

### Binary Search Tree

A custom binary search tree organizes packets according to their lengths. Smaller lengths are inserted into the left subtree, while larger lengths are inserted into the right subtree.

Duplicate lengths increment a frequency counter. In-order traversal displays packet lengths in ascending order.

### Graph

A directed graph represents communication between network endpoints. Each endpoint is a vertex, and communication from a source to a destination represents a directed edge.

The graph is implemented using a hash table containing sets of destination addresses.

### Set

Sets store unique destination addresses and simulated firewall rules. They prevent duplicate entries and support efficient membership checks.

### Vector

Vectors store parsed CSV fields and provide temporary storage for sorting packet records without changing the original linked list.

## Searching and Sorting Algorithms

Address searching is implemented using the `find()` function of an unordered map. Its average time complexity is O(1).

Packet sorting is implemented using `std::sort()` and a comparison function that compares packet lengths. Its time complexity is O(n log n).

The binary search tree also uses in-order traversal to display distinct packet lengths in ascending order.

## Time Complexity

- Linked list insertion: O(1)
- Queue insertion and removal: O(1)
- Stack insertion and removal: O(1)
- Address searching: O(1) average, O(v) worst case
- Binary search tree insertion: O(h)
- Binary search tree traversal: O(k)
- Communication graph traversal: O(v + e)
- Traffic alert scanning: O(v)
- Firewall rule insertion and removal: O(log(b + 1))
- Firewall simulation: O(n log(b + 2))
- Packet sorting: O(n log n)
- Recent packet display: O(n), because the stack is copied

Variables:

- n = number of valid packets
- v = number of unique endpoints
- e = number of unique directed communication edges
- h = height of the binary search tree
- k = number of distinct packet lengths
- b = number of blocked addresses
- p = number of distinct protocols

## Space Complexity

The overall space complexity is O(n + v + e + k + b + p), assuming bounded-size packet fields.

The sorting operation requires an additional O(n) space for its temporary vector. Copying the stack also requires O(n) temporary space.

## CSV File Format

The CSV file must contain the following column names:

```csv
No.,Time,Source,Destination,Protocol,Length,Info
```

Example:

```csv
1,0,192.0.2.1,192.0.2.2,TCP,60,SYN
2,0.1,192.0.2.2,192.0.2.1,TCP,60,"SYN, ACK"
3,0.2,192.0.2.1,192.0.2.3,DNS,90,Query
```

The sample addresses are reserved for documentation and testing.

## Error Handling

The application handles the following errors:

- Missing input files
- Missing or invalid CSV headers
- Missing required CSV columns
- Incorrect numbers of CSV fields
- Invalid packet lengths
- Negative packet lengths
- Empty source or destination addresses
- Addresses not found during searching
- Invalid menu selections
- Empty firewall rule addresses

Invalid packet records are skipped and counted rather than causing the entire application to terminate.

## Testing and Results

The application was compiled using C++17 with compiler warnings enabled. A synthetic CSV file was used to produce repeatable testing results.

| Test | Expected and observed result |
|---|---|
| Load sample CSV | 5 valid packets and 1 skipped row |
| Traffic summary | 370 bytes and 3 unique endpoints |
| Search 192.0.2.1 | 3 sent, 2 received, 190 bytes sent |
| Search nonexistent address | Address not found |
| Packet length tree | 40, 60, 90, 120 bytes |
| Sort packets | 40, 60, 60, 90, 120 bytes |
| Block 192.0.2.2 | 3 blocked and 2 allowed |
| Remove firewall rule | 0 blocked and 5 allowed |
| Traffic alerts | No threshold alerts |
| Missing input file | Error message |
| Invalid menu selection | Invalid choice message |

The actual console output is included in `test_output.txt`.

## Limitations

The application analyzes previously captured network traffic rather than monitoring network traffic in real time.

The firewall is a simulation and does not block actual network connections. Traffic alerts use fixed thresholds and do not prove that malicious activity has occurred.

The binary search tree is not self-balancing, which may reduce performance with certain input sequences. The CSV parser does not support multiline quoted fields.

Firewall rules are not saved after the program terminates.

## Future Improvements

- Implement real-time packet processing.
- Use a self-balancing binary search tree.
- Implement configurable traffic alert thresholds.
- Add persistent firewall rules.
- Reduce duplicate packet storage.
- Add automated regression testing.
- Develop a graphical user interface.

## Conclusion

The Network Security Analyzer demonstrates how multiple data structures and algorithms can work together to solve a practical cybersecurity problem.

The project provides experience with network traffic analysis, searching, sorting, file processing, error handling, and algorithm complexity while demonstrating the concepts covered throughout CS 210.
