# wordfreq

A small C command-line tool that prints the `N` most frequent words in a text file.

## Build

```sh
make
```

## Usage

```sh
./wordfreq <file> <N>
```

For example:

```sh
./wordfreq txt/sample.txt 5
```

Or use the Makefile target:

```sh
make run ARGS="txt/sample.txt 5"
```

Words consist of consecutive letters and digits. Matching is case-insensitive, and results are ordered by frequency (highest first), with alphabetical ordering for ties. Words longer than 99 characters are rejected.

## Clean

```sh
make clean
```
