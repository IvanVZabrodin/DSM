https://www.desmos.com/calculator/wnyxznhxkn

# How to build

Compile it with `g++ assembler.cpp -o dsm`

# Language

One instruction per line, comments from `#` to EOL. Whitespace does not matter (I hope).

## Literal

Literals can be three types:
- value
- memory address
- register number

### Value

Does not need any prefix, just write the number

### Memory address

Prefixed by `m`. For example, `m18` points to the 18th location in memory. Memory also stores the program.

### Register number

Currently there are __16 registers__, so the registers are denoted by `r[1-16]`.

#### Defaults
- `r1` is the accumulator (the default for outputs of maths operations)
- `r16` is the input buffer out

### PC Skip

Prefixed by `l`, and means to go forward that many lines. Useful for skipping a line or two if a condition is not met.

## Syntax
The language is very similar to assembly, but with some differences.
All variables and labels are just syntactical sugar for addresses, be it memory or registers.

### Labels

Labels are denoted by `label`, and just point to the memory address of the line after it. They can be used for data by putting them at the end of the program, and if you need multiple you must allocate the specific amount of addresses before making the next label.

### Variables

Variables are denoted by `var`, and have the arguments of `name`, `loc` and `def?`. `name` is the name used to refer to it, `loc` is the literal that it actually is, and `def?` is optional and gives `loc` a default value (in reality it just places a `mov` instruction at the location of the declaration). They are unscoped.

## Allocating memory

Memory can be allocated using `times`, with the first argument being the number of addresses being allocated, and the second argument being the value.

## Instructions
0	`noop`			    - no operation this cycle <br>
1	`add a b c?`		- put a + b into c or accumulator<br>
2	`sub a b c?`		- put a - b into c or accumulator<br>
3	`mul a b c?`		- put a * b into c or accumulator<br>
4	`div a b c?`		- put a // b into c or accumulator<br>
5	`mod a b c?`		- put a % b into c or accumulator<br>
6	`mld a b`			- load the value at memory address a into b<br>
7	`rld a b`			- load the value at register number a into b<br>
8	`out a`			    - put a into the output stack<br>
9	`mov a, b`		    - move b into a<br>
10	`hlt`				- stop<br>
11	`jmp a`			    - set pc to a<br>
12	`je a b c`		    - set pc to c if a == b<br>
13	`jne a b c`		    - set pc to c if a != b<br>
14	`jgt	a b c`		- set pc to c if a > b<br>
15	`jlt a b c`		    - set pc to c if a < b<br>
16	`mst a b`			- set the value at memory address a (as a literal, i.e a could be 4 and it would be mem 4) to b<br>
16	`rst a b`			- set the value at register number a to b<br>
17	`inc a`			    - increment a<br>
18	`dec a`			    - decrement a<br>
19	`read a`			- pop the latest input from the input buffer into a or r16<br>

# Running the code

1. Write the code into a file.
2. Run the code with `dsm filename` and copy the output.
3. Open https://www.desmos.com/calculator/wnyxznhxkn
4. Replace `p = []` with `p = [The numbers from the output]`
5. Press reload
6. Unpause the timer

# Misc

More info can be found in `ISA.txt`
