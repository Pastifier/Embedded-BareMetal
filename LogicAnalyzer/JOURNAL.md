# Journal

Okay. I have a 24MHz 8CH logic analyzer; I'm assuming GNDs need to be connected for the reference point...

Here's how we'll do things:

To start, I'm going to need to understand what a logic analyzer is actually doing, so I have pulseview installed.

## Plan

I'm going to create a simple program that drives some arbitrary pins high and low to see what the logic analyzer is doing to pulseview

## Comments

Problem: AAand right off the bat, it doesn't recognise my logic analyzer with any of the listed drivers. Yikes.
Fix: Use Zadig to install the driver. Now, I'll try creating the sketch

I tested with cycles that can be verified using your eyes, and it was quite accurate!
![First test](../Assets/LogicAnalyzer/FirstDataGraph.png)
Now, I'm going to test cycles that are impossible to verify with your eyes
![Using logic analyzer to read very fast signals](../Assets/LogicAnalyzer/VeryFast.png)

Additionally, I tested all of them one-by-one to verify that noon.com didn't rip me off (they didn't!)
...
Now, I just _have_ to test them all at once don't I? x3
![Testing all pins with alternating signals](../Assets/LogicAnalyzer/AllPins.png)
