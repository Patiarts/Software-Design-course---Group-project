# COMP.SE.110 — Group assignment repository

This repository is meant for storing your work regarding the group assignment in the Software Design course.

Modify this file as appropriate for your group assignment.

## Work Allocation Plan

| Group member      | Working area          | Time / week (hour)|
|-------------------|-----------------------|-------------------|
| Patrik Reitkivi   | GUI, Coding           | 7-10              |
| Zorhan Salami     | Model, Controller     | 7-10              |
| Saba Asif         | Design and Planning   | 6-8               |
| Nabila Anwar      | Design and Planning   | 6-8               |     

# Requirements and Usage
## With Qt-Creator
### Windows
Download Qt-creator from the [official website](https://www.qt.io/download-dev) and open GoatProject.pro file inside the editor. Then, you can run the program with the run button.

### Linux
Consult your package manager to download qt-creator.

On Ubuntu and Mint, you can download qt-creator with,
```bash
sudo apt install qtcreator
```

On Arch linux, you can download qt-creator with the following command.
```bash
sudo pacman -S qt-creator
```

Then, open GoatProject.pro inside the editor and run the program with the run button.

### Usage
Click on open project.
![Usage1](docs/usage1.png)

Choose GoatProject.pro file and open it.
![Usage2](docs/usage2.png)

Run with the run icon at the bottom left.
![Usage3](docs/usage3.png)

## With QMake/CMake
### Windows
Unfortunately, I cannot guide you how to get QMake or CMake on Windows.

### Linux
Consult your package manager to download CMake. QMake usually comes along when you download Qt-creator.

On Ubuntu and Mint, you can download CMake with,
```bash
sudo apt install build-essential
```

On Arch linux, you can download CMake with the following command.
```bash
sudo pacman -S base-devel
```

After you've verified that they are on your $PATH, you can use them to build the application and run it.

### Usage
With CMake, go to project root directory and run,
```bash
cmake -S. -Bbuild
cmake --build build
```

With QMake, from the project root directory run,
```bash
qmake
make
```

After this, the executbale is built inside *build/*. You can run the application by running,
```bash
./path/to/GoatProject
```
In this case,
```bash
./build/GoatProject
```

# Screenshot
As required in the TA meeting.

![Imgae](docs/image.png)

# AI Usage

## Model
I have used AI to help me with understanding the API used. Specifically, to understand the quercy parameters like the date format for weather data and to form the latitude and longitudes for the cities. For the traffic api, I had to figure it out by own since AI was not helpful. I also used AI to help me match QDateTime format with the date query parameter required for the weather api. Last but not the least, I also used it to help with debugging purposes when compiling the code.

## Controller
When writing the controller code, after I wrote the whole code I had to use AI to fix a lot bugs. For example, due to aysnchronous nature of model components, I had missed handling such cases which was evident to me after I scanned the code with Cursor. It also helped me detect dangling pointers which was used after racers were in the view components but I forgot to update them in the controller.
