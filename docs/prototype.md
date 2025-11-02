# Plans

We have decided to visualize the weather data of Filand along with Traffic data. For visual representation, we are going to plot the temperature data vs. the time in a 2D plot and along the graph we are goint to have a point race to the right whose speed will be controlled by the traffic data the slopes of the plot itself.

For the weather API, we plan to use the api from Finnish Meteorological Institute: [Click me](https://en.ilmatieteenlaitos.fi/open-data-manual)
For the traffic API, we plan to use the api from Digitraffic: [Click me](https://www.digitraffic.fi/en/road-traffic/)

But these are not the final API, since we are still considering other API based on our requirements and we may change it if we find better alternatives.

## Planned Technology

We plan to use C++ for this application. To be specific, we plan to use Qt library since they have all the necessary elements required for fetching data, parsing the JSON response we get and visualizing the data.

## Rough Idea of the components

Below is a rough sketch showing what components are required for the application and how they interact with each other.

![Component Image](/docs/components.png)

## Figma Prototype

Here's the link to the Figma prototype: [Click me](https://www.figma.com/community/file/1566803994388904756)

![Figma Image](/docs/figma.jpg)