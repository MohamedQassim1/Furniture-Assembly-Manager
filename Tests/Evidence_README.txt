CS212 | Furniture Assembly Request Manager | Project 145
Current evidence refresh: 7 December 2026
Source commit c64c9c752101b905811683c971c763610b1c6a62 (unchanged eight source files).
Fresh GCC and Clang strict C++17; 113/113 console checks; ASan/UBSan with leak detection; direct assertions; separate all-in-one build passed. The 18 input/output/CSV/JSON files are byte-identical to prior evidence. Execution_Summary.txt contains fresh test runner output; Screenshots/ contains nine fresh actual Linux terminal captures (not Windows screenshots). The approved report and Test_Cases.pdf preserve earlier verified evidence for the same source.
Adjacent source fingerprint (current algorithm: sorted filename + NUL + raw SHA-256 digest per file): 5e767336608598884d6c4b765771da903f4b6f4fb75b0d30bdeffa8d5ed24ce6
Historical fingerprint (sorted filename + NUL + exact source bytes + NUL): 63e5b1467c00526b19425658679959cdadc10ddf090279a35a437fcd18979345; independently reproduced. Neither fingerprint is a Git commit.
Reproduce: g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror main.cpp -o Furniture
python3 Tests/run_tests.py ./Furniture all ./test-output
Use the actual executable path on Windows. Test data is fictional. Finite tests do not prove exhaustive correctness. Windows demo laptop remains to be checked.
