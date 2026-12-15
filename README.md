# Space Game
This is a fun side project that I began working on out of boredom over winter break. It's entirely played in the terminal.

## Big Picture
In this game, the player takes the role of leading a space port on some distant moon from a small space colony to a large space hub. 
The player must search for optimal alloy veins and gas reservoirs, combining the different alloys and fuels found in the moon to design
better materials with different characteristics depending on the objective. A material with higher thermal resistance, for example, would
be great for a rocket, and an alloy with greater compressive strength would be better suited for structures. 

## Mechanics
Ore veins naturally exist on the moon, and contain alloys with the following properties ranging in stats from 1-100:
- Thermal Resistance (THR)
- Compressive Strength (COS)
- Tensile Strength (TES)
- Density (DE)

Alloys can also contain three additional characteristics that don't directly affect the material's properties, but the closer these
three properties are to each other, the greater the other alloy's properties will be. These characteristics are known as the harmonic factors:

- HF-A
- HF-B
- HF-C

The bonus from each can be found using the equations below:

```math
\text{Thermal Resistance Bonus} = \frac{\text{MAX\_BONUS}}{1 + \sqrt{|A - B|}}
```
```math
\text{Thermal Resistance Bonus} = \frac{\text{MAX\_BONUS}}{1 + \sqrt{|B - C|}}
```
```math
\text{Thermal Resistance Bonus} = \frac{\text{MAX\_BONUS}}{1 + \sqrt{|C - A|}}
```

Finally, the smallest of the three bonuses is the bonus of the alloy's density stat. 
## Commands
To get started, when you run this program, just type "help" and press enter. Doing this will display all of the available commands. 
