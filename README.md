# sandpile

Pour a pile of sand on one spot and see what shape it makes.

![100,000 grains](pile.png)

## The rule

Any spot with 4 grains tips over and gives one grain to each neighbour (up, down, left, right). That might make the neighbours tip over too, and so on, until everything has 3 grains or less.

That's the only rule, and you still get that pattern out of it.

## Running it

```
g++ -O2 -o sandpile sandpile.cpp
./sandpile 3000                # prints it in the terminal
./sandpile 200000 pile.ppm     # saves a picture instead
```

Colors: dark blue is 0 grains, teal is 1, gold is 2, coral is 3.

More grains takes longer. 100,000 is about a second, a million will take a while.
