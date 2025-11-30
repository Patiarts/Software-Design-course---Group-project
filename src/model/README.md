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
