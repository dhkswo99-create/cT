#include <string>
#include <vector>

int gcd(int a, int b) {
    int r;
    while (b != 0) {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int solution(std::vector<std::vector<int>> signals)
{
	int count = static_cast<int>(signals.size());
    int maxNum = signals[0][0] +
			     signals[0][1] +
			     signals[0][2];
	std::vector<std::vector<int>> signalInfoList;
	for (int ix = 0; ix < count;++ix)
	{
		signalInfoList.push_back({
			signals[ix][0],
			signals[ix][1],
			signals[ix][0] +
			signals[ix][1] +
			signals[ix][2]
		});
        maxNum = (maxNum * signalInfoList[ix][2]) /gcd(maxNum,signalInfoList[ix][2]);
	}
	int yellow = count; // 이 값이 0이면 모두 노란 불
	for (int clock = 1; clock < maxNum; ++clock)
	{
		yellow = count;
		for (std::vector<int> si : signalInfoList)
		{
			if (clock - si[0] <= 0) continue;
			else if ( ( (clock - si[0]) % si[2] ) <= si[1]  && ((clock - si[0]) % si[2]) > 0)
			{
				yellow -= 1;
			}
		}
		if (yellow == 0) return clock;
	}
	return -1;
}
