<h1 align="center">expression-compiler</h1>
<p align="center">
Compiles arithmetic expressions (<code>4+4/3-22</code>, <code>a+b*2</code>, ...) into x86-64
assembly. Supports <code>+ - * /</code>, parentheses, unary minus, and variables.
Variables become command-line arguments of the compiled program.
</p>

## Build

```
make
```

Produces `build/excc`.

## Usage

```
./build/excc "<expression>" [-o output.s]
```

This prints the expression, the variable-to-argument mapping, the AST, and
writes the generated assembly to `output.s` (default `out.s`). To get a
runnable binary, assemble it yourself:

```
gcc out.s -o prog
./prog <var-values...>
```

Or use the helper script to do all of that in one shot:

```
./compile+run.sh "a+b*2" 3 5
```

## Example

```
$ ./build/excc "4+4/3-22"
AST:
BinOp(-)
  BinOp(+)
    Num(4)
    BinOp(/)
      Num(4)
      Num(3)
  Num(22)
...
$ gcc out.s -o prog && ./prog
-17
```

## Layout

- `src/` — lexer, parser, AST, codegen, and the `excc` CLI
- `build/` — generated objects and the `excc` binary (`make clean` removes it)
- `compile+run.sh` — compile, assemble, and run an expression in one step
