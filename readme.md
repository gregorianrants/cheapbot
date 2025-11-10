# cheapbot
cheap bot is a robot i am making using the pi pico and a bunch of hardware i have lying around that i want to do something with. in particular i salvaged the chassis i made for an earlier raspberry pi robot. i really liked the way i mounted optical slot encoders using lego technic and didnt want it to go unused.  for components i didnt have i used the most basic parts, going for basic electronic components that are pennies rather than buying circuit boards with bells and whistles that is what makes this project "cheap" bot.

in building cheapbot i am messsing about with various different ways of doing things in an experimental fashion.  there will be multiple repos as i try different ideas out. i am not even decied on whether arduino-pico or micropython is the way to go.

# what is this repo

this repo programs the pico using arduino pico and platform-io.  the idea was to use the encoders to measure the speed of the wheels when different power is applied to the motors. then use this to create a map between power and speed.

i achieved measuring the speed of the wheels, afterwards i decided to implement it in micropython. see repo #todo. after implementing in micropython i realised that the speed you get for a power is not predictable repeatable. see the next repo done in micropython to see where i went with this.


