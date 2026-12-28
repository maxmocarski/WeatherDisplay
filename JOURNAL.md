---
title: "Weather Display"
github: "https://github.com/maxmocarski/WeatherDisplay"
description: "My parents weather display they have had for 15 years, I want to make another one that will last as long. My goals are to keep this as simple as possible, so that it can last long, tell the inside and outside temperature accutately and reliably."
created_at: "2026-12-15"
total_time: "16h"
---

# December 15, 2026: Started the idea and made the plan for this.
<!-- fabricate:entry 6448 -->

I started this project for two reasons.
1. to take a break from pacebot and comeback to it with maybe some new learning and a fresh mind.
2. My parents have had this weather display for a long time, and I want to make them another one that will actaully last. 

Here is the base plan, I will revise this later:

Get a 3.5 or 4 inch SPI lcd module, use a nodemcus or an esp32-c3 to contrl the display and hold the firmware, get a breakout board sensor module to detect air humidity and use buttons to control the esp32 I will use. Then create a CAD model for the case that will encapsulte the screen, breakout board and esp32 for the indoor module. Then create the outdoor module, with battery holders that I have, a esp32 c-3 that I have to save on battery, and the braekoutboard to meausr etemperture and humidity, and create the cad Model for that, adding in holes and handles so that it can be placed any where. If that is too complex, then just using a wire, which might be what I go with to keep this project simple. 

I will start the schematic today, and most likely finish tommorow, I will try to get the BOM done tommorow as well then work on the CAD on Thurs-Sat.

![](https://fabricate.hackclub-assets.com/8be95c059f482e54bc2912172adb52404bcaea30c0157c1c28f33a438f225771/image-jpeg/Untitled%20design%20%284%29.jpg)

**Total time spent: 1h**

# December 16, 2026: Got the BOM and explained the systems
<!-- fabricate:entry 6636 -->

OK created the BOM for this project. Decided to go with the wire method to make this easy to make and easy to understand. I havent really worked to much with weather stuff, but I have taken apart a thermostat in class and I had to do I project on it so I sort of get the gist. Bascially, there is a sensor that detects how much moister there is in the air by using two electrodes sandwhciing a metal oxide, nd when there is more water in the air (more moist air) the metal oszide absorbs water vapor increasing the capacitance between the two electrodes allow them to detect the moisture in the air.

its simialr with tmeratures, which sends electrcity though a pure metal thats expansion temps and expanstion conductivity are known so when a small current goes though it the higer the resistance the higher the temperature can be derrived from the resistance created by the metals temperature.

![](https://fabricate.hackclub-assets.com/3e7dd78e7b96c35edb3f04623e0ce654e6e58696e5f69cc172bcf9302f747463/image-png/image.png)

**Total time spent: 1h 30m**

# December 18, 2026: Brainstorming
<!-- fabricate:entry 6871 -->

Brain storming: 
thinking of ideas of what to put onto the display so I got some examples: 

One thing I noticed is how much information some of these weather stations try to fit onto such a small screen. Considering that this is going to be for my parents I want them to be able to glance at it from across the room and know what the temperature is outside.

Here is what I am thinking of including so far:
- Indoor temperature
- Outdoor temperature
- Indoor humidity
- Daily high and low temperatures
- Time and date
- Temperature trend indicators
- Fahrenheit and Celsius toggle
I am also considering adding a small graph showing the temperature over the past 24 hours, although I might make that a separate page accessible through one of the buttons.

Originally, I wanted to keep this project simple, which is funny becvause now  I am considering making a custom PCB for it. Will do tommowrow.

![](https://fabricate.hackclub-assets.com/7b83bf9f89b664b5d0ca6593312936ac50bfe5fa4eae8b557cf9288c94862f90/image-png/Screenshot%202026-12-18%20231413.png)
![](https://fabricate.hackclub-assets.com/7a1c6a652bfeaaee64d407ce5b1e13861cd7a22f11052721ebaf982ea12452f8/image-jpeg/spr-home-weather-stations-test-la-crosse-technology-lisa-pezzuto-07-ed53c5223241427d8f89a8d01afc457f.jpeg)
![](https://fabricate.hackclub-assets.com/e981cc064b671636da9f87969b4b2ead569be644208ab66a7b0946881f329e41/image-jpeg/469801_30062_L2.jpg)
![](https://fabricate.hackclub-assets.com/8e2f57810e277c9fe0878e5fb203a8dfbaeeca13fb23b18cea9fc8f0ff8d6fe5/image-jpeg/EID8287_800.jpg)
![](https://fabricate.hackclub-assets.com/90ec267e4fc739ce17f564767f2d50beeff578607001d7ded5eec9c8f9bca5cd/image-jpeg/WEb-Display.jpg)

**Total time spent: 1h**

# December 23, 2026: BRAN BLAST
<!-- fabricate:entry 7546 -->

## Overview
Just thought about it, why shoudl i limit the weather display to just a display for weather?
Ok that soudns wierd and makes no sense, however, I was thinking about how I cna make this display better in bed last night, and i want thinking, what if I jsut combined all of the extra stuff we have on the kitchen? Like if I integrated a speaker? and had the display control my TV, I made it so my homelab hosts a smart assistant, and I could connect the display so i cna use that smart assistant on it aswel rather then just my phone and computer. I attached an image of what I am thinking, just a rough sketch right now.

New Plan:
From the last project I learned a ton about makign custom PCBS online and I think i could make one for this project aswell, to cut on costs and to make this a polished-ish project from the get go.

- Have the display and weather orignal idea
    -Add in speakers
    -Add in a phone stand/pad (for when you want to charge and play music from it)
    -Maybe add a feature that can hold its own music that you cna download, so that you dont have to have your phone always close and you dont have to share your instagram reel audio with the entire family
- Make the case
    -Make it easy for the PCB to fit inside
    -Model it so a simialr shape as the window sill, or have the stand be made for my window sill.
- Get the BOM together
    -Make the whole interface first. planning it out, make sure the node mcu will work, pivot if needed
    -Make it simple but also look good, I think a coros like look will suit this well (inspiration attached)

![](https://fabricate.hackclub-assets.com/c36b4d8ec682696ea920d8f2659c8ec8e36b4fdc4db0451ae201fbbbad09dc04/image-png/image.png)

![](https://fabricate.hackclub-assets.com/88ec1bc0102fdae0a38e2972e715ea11752338309b3f720269a37d97395c7ef0/image-png/image.png)

![](https://fabricate.hackclub-assets.com/622f469a0795727fcf5bcacffd487172285f5b5467afa7bcafb65304fb785122/image-png/image.png)

Cant wait for this project.

**Total time spent: 1h 30m**

# December 25, 2026: Pcb and parts down
<!-- fabricate:entry 7821 -->

Updated the bom with the parts I will use
put it on github

Got the PCB done, also I decided to add a presence sensor because, if its going to be on all of the time, then it would be nice to not have it blaring on all night, so when theres isnt any presance I will set the back light sensor to a 0 (off) and during darker hours I will make sure to keep the back light lowe, and if a person touches the sreen then i will increase the backlight a lot.

Put everything on Github too. Updated the readme.md and added the BOM and harware folder

![](https://fabricate.hackclub-assets.com/3b1423fbb6c09b2c844791db2516efc2172691cc041f9ce8acdbc6af3d9aa8ce/image-png/Screenshot%202026-12-25%20150708.png)
![](https://fabricate.hackclub-assets.com/c8ef875a67774359b264c794ea41ce927680275afbcf024d898294582c664f66/image-png/Screenshot%202026-12-25%20150719.png)

**Total time spent: 4h**

# December 26, 2026: CAD
<!-- fabricate:entry 8010 -->

Got the CAD modeling done, was kind of a slog, but i got it done.
learned a couple of new things, liek how long it takes to make the honeycomb holes, and how finicky the contraints are on hexagons. 
The project is basically almost done, all I have to do is write the readme, get the firmware done, which should be hard, and then submit the final design.

![](https://fabricate.hackclub-assets.com/261ddf13aeee38a0604a3c11f418a1937f1c5c6ba415aec00f53e0c13f2465c8/image-png/Screenshot%202026-12-26%20230621.png)
![](https://fabricate.hackclub-assets.com/84e87c4be47d584535ddaddac66f3937b058ed8a634eee43ff05e4bef05102cb/image-png/Screenshot%202026-12-26%20230630.png)

**Total time spent: 4h**

# December 27, 2026: BOM, README.md and Firmware
<!-- fabricate:entry 8150 -->

Alright, finshed up the final BOM, the readme.md and the firmware in arduino IDE.

For the BOM, I added the price of the custom PCB, I am usign JLCPCB as it will be cheaper than PCBway.
For the firmware I made it pretty simple similar to my desktop homelab display, I added a national weather service waether jsut incase the temperature sensor bugs out annd it can corroborates its values.
For the readme.md I made it easy to parse, I have realised that typing paragraphs makes life harder, I feel like now that I am out of supplemetal territory, my writing amount has gone down drastically, I kind of leave out the new learning aspect btu with this project its more like refining my skills rather than getitng new ones, liek for instance I have gotten alot better at KiCAD and FreeCAD, both of which I was familiar with but I have gotten a ton better. However I did tap into my supplemtal writng skills beacsue I feel liek the readme looking nice and being precise is more important that it being short and sweet. 
Also on the readme.md I used some .md feautres I saw on instagram like the dropdown feature, which I think is pretty cool.


![](https://fabricate.hackclub-assets.com/d8908033026128072ce289d314fb8551b4f0e9d7c830b997515571c1fa7f0038/image-png/image.png)

**Total time spent: 3h**
