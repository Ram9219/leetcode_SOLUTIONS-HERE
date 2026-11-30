
class MyCalendarTwo {
public:
    vector<pair<int, int>> booking;
    vector<pair<int, int>> overlap;

    MyCalendarTwo() {}

    bool book(int startTime, int endTime) {

        // Check triple booking
        for (auto& x : overlap) {

            int s = x.first;
            int e = x.second;

            if (startTime < e && endTime > s) {
                return false;
            }
        }

        // Find double booking
        for (auto& x : booking) {

            int s = x.first;
            int e = x.second;

            if (startTime < e && endTime > s) {

                int overlapStart = max(startTime, s);
                int overlapEnd = min(endTime, e);

                overlap.push_back({overlapStart, overlapEnd});
            }
        }

        booking.push_back({startTime, endTime});

        return true;
    }
};
