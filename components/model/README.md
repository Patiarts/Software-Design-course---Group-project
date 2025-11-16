# Usage
To compile the code first we use qt meta object compiler.
```bash
moc http-client.h -o moc_http-client.cpp
moc weather.h -o moc_weather.cpp
moc traffic.h -o moc_traffic.cpp
```
Then we compile the example main progem with,
```bash
g++ -fPIC -I/usr/include/qt6 main.cpp http-client.cpp weather.cpp traffic.cpp moc_http-client.cpp moc_weather.cpp moc_traffic.cpp -lQt6Core -lQt6Network
```

For this, we need to have the Qt library installed on your device.

# AI Usage
I have used AI to help me with understanding the API used. Specifically, to understand the quercy parameters like the date format for weather data and to form the latitude and longitudes for the cities. For the traffic api, I had to figure it out by own since AI was not helpful. I also used AI to help me match QDateTime format with the date query parameter required for the weather api. Last but not the least, I also used it to help with debugging purposes when compiling the code.
