#include <bits/stdc++.h>
using namespace std;

int main() {
    int processSize, pagesize;
    cout << "Enter the size of the process: ";
    cin >> processSize;
    cout << "Enter the page size: ";
    cin >> pagesize;

    int totalPages = processSize / pagesize;
    if(processSize % pagesize != 0) {
        totalPages++;
    }

    vector<int> pageTable(totalPages);
    cout << "\nEnter Frame Number for each Page:\n";
    for (int i = 0; i < totalPages; i++) {
        cout << "Page " << i << " -> Frame: ";
        cin >> pageTable[i];
    }

    cout << "Enter the logical address : ";
    int logicalAddress;
    cin >> logicalAddress;

    cout << "\nPage Table:\n";
    cout << "Page\tFrame\n";
    for(int i=0; i<totalPages; i++) {
        cout << i << "\t" << pageTable[i] << "\n";
    }

    int pageNumber = logicalAddress / pagesize;
    int offset = logicalAddress % pagesize;

    if (pageNumber < totalPages) {
        int frameNumber = pageTable[pageNumber];
        cout << "Physical Address for logical address " << logicalAddress << ": " << (frameNumber * pagesize + offset) << "\n";
    } else {
        cout << "Invalid logical address." << '\n';
    }

    return 0;
}