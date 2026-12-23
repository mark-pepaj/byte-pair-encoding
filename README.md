# Byte-pair Encoding

## Overview
Byte-pair encoding is an algorithm commonly used for text compression and for tokenizing text used for training/inference on large language models (LLMs).

It works by finding pairs of bytes which occur frequently and substitutes the pair that appears the most with a new id.
This process is then repeated a number of times, resulting in a lossless compression of the bytes.
It's lossless because we keep track of the mapping from a particular pair to a particular id.

### Example:

This example (taken from Wikipedia [Byte-pair encoding](https://en.wikipedia.org/wiki/Byte-pair_encoding)) uses a string of characters to showcase how the algorithm works:

Given the string below, we count the frequency of each pair:

  `aaabdaaabac`
    
- "aa": 4
- "ab": 2
- "bd": 1
- "da": 1
- "ba": 1
- "ac": 1

The pair "aa" occurs four times. We replace it with some symbol 'Z'

  `ZabdZabac,  where Z=aa`

Now the pair "ab" occurs most commonly. Replace it with 'Y'

  `ZYdZYac,  where Z=aa, Y=ab`

"ZY" can be replaced with 'X'

  `XdXac,  where Z=aa, Y=ab, X=ZY`

In this way, the algorithm achieves lossless compression since we can go back to the original data by using the vocabulary we built `(i.e. Z=aa, Y=ab, X=ZY)`:

  `XdXac --> ZYdZYac --> ZabdZabac --> aaabaaabac`


## Training the Encoder
Coming Soon
## Encoding
Coming Soon
## Decoding
Coming Soon
