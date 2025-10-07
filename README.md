# Pi-Search

A simple program to determine Pi digits in base 256.

## Synopsis

```bash
pi-search <start block> <threads>
```

## Description

The program determines all Greek Pi digits and stores them into a series of files
named:

```txt
pi-search-0000000000
pi-search-0000000001
pi-search-0000000002
pi-search-0000000003
pi-search-0000000004
pi-search-0000000005
...
```

The 0-padded number indicates the block number.

The default block size if 2^16 and it is hardcoded. It can be modified by 
editing `defines.h`, but it cannot be made a parameter for it is used as the
lenght of an array with automatic storage duration.

### Parameters

#### Start Block

Tells what block to elaborate firstly. If block size is 2^16 and `start block`
is 2 the first digit that is going to be determined is the digit #131072 and the
first file to be printed will be `pi-search-0000000002`.

#### Threads

The number of threads to use to do the actual calculation. An additional thread
is used to print files.

## License

This software is licensed under the terms and conditions of the MIT license, see
the file `LICENSE`.
