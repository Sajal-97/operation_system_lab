#include<bits/stdc++.h>
using namespace std;

class Segment {
    int base;
    int limit;

public:
    Segment(int base, int limit) {
        this->base = base;
        this->limit = limit;
    }

    int getBase() {
        return base;
    }

    int getLimit() {
        return limit;
    }
};

int main() {
    int numSegments;
    cout << "Enter number of segments: ";
    cin >> numSegments;

    vector<Segment> segments;
    for (int i = 0; i < numSegments; i++) {
        int base, limit;
        cout << "Enter base for segment " << i << ": ";
        cin >> base;
        cout << "Enter limit for segment " << i << ": ";
        cin >> limit;
        segments.emplace_back(base, limit);
    }

    int segmentNumber, offset;
    cout << "Enter segment number : ";
    cin >> segmentNumber;
    cout << "Enter offset: ";
    cin >> offset;

    cout << "\nSegment Table:\n";
    cout << "segment\tBase\tLimit\n";
    for(int i=0; i<numSegments; i++) {
        cout << i << "\t" << segments[i].getBase() << "\t" << segments[i].getLimit() << "\n";
    }
    
    if (segmentNumber < numSegments) {
        Segment seg = segments[segmentNumber];
        if (offset < seg.getLimit()) {
            int physicalAddress = seg.getBase() + offset;
            cout << "Physical Address for segment " << segmentNumber << ", offset " << offset << " : " << physicalAddress << "\n";
        } else {
            cout << "Offset exceeds segment limit.\n";
        }
    } else {
        cout << "Invalid segment number.\n";
    }

    return 0;
}