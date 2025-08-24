#include <bits/stdc++.h>
using namespace std;

const char base32LookupTable[32] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                    '8', '9', 'b', 'c', 'd', 'e', 'f', 'g',
                                    'h', 'j', 'k', 'm', 'n', 'p', 'q', 'r',
                                    's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};

bool isWithinRange(double v, pair<double, double> range)
{
    return v >= range.first && v <= range.second;
}

uint32_t convertValueTo32BitRepresentation(double value, double minRange, double maxRange)
{
    double l = minRange;
    double r = maxRange;
    uint32_t res = 0;

    for (int pos = 0; pos < 32; pos++)
    {
        double mid = (l + r) / 2;
        pair<double, double> r1 = {l, mid};
        pair<double, double> r2 = {mid, r};

        bool isWithinR2 = isWithinRange(value, r2);

        if (isWithinR2)
        {
            res |= (1u << (31 - pos));
            l = mid;
        }
        else
        {
            r = mid;
        }
    }

    return res;
}

uint32_t convert64LatTo32Representation(double lat)
{
    return convertValueTo32BitRepresentation(lat, -90.0, 90.0);
}

uint32_t convert64LonTo32Representation(double lon)
{
    return convertValueTo32BitRepresentation(lon, -180.0, 180.0);
}

// Space filling curve - https://www.youtube.com/watch?v=RU0wScIj36o
uint64_t computeZOrderValue(double lat, double lon)
{
    uint32_t smallLat = convert64LatTo32Representation(lat);
    uint32_t smallLong = convert64LonTo32Representation(lon);

    uint64_t z = 0;
    for (int i = 0; i < 32; ++i)
    {
        uint64_t latBit = (smallLat >> (31 - i)) & 1u;
        uint64_t lonBit = (smallLong >> (31 - i)) & 1u;

        z = (z << 1) | lonBit;
        z = (z << 1) | latBit;
    }

    return z;
}

vector<uint8_t> getChunkedValues(uint64_t z)
{
    uint8_t curr_chunk = 0;
    vector<uint8_t> chunks;
    chunks.reserve(64 / 5);

    for (uint8_t pos = 0; pos < 64; pos++)
    {
        uint8_t bit = (z >> (63 - pos)) & 1u;
        curr_chunk = (curr_chunk << 1) | bit;

        if ((pos + 1) % 5 == 0)
        {
            chunks.push_back(curr_chunk);
            curr_chunk = 0;
        }
    }

    return chunks;
}

string calculateGeohash(double lat, double lon)
{
    uint64_t z = computeZOrderValue(lat, lon);
    vector<uint8_t> chunks = getChunkedValues(z);

    string geohash;
    for (const int &val : chunks)
    {
        geohash.push_back(base32LookupTable[val]);
    }

    return geohash;
}

int main()
{
    double lat = 25.4741929;
    double lon = 80.3471551;

    string valueFromLibrary = "tu90um7jbm";
    string valueFromOurImplementation = calculateGeohash(lat, lon); // tu90um7jbmtp

    cout << "valueFromLibrary " << valueFromLibrary << endl;
    cout << "valueFromOurImplementation " << valueFromOurImplementation << endl;
}
