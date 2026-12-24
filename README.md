# Byte-pair Encoding

## Overview
Byte-pair encoding is an algorithm commonly used for text compression and for tokenizing text used for training/inference on large language models (LLMs).

It works by finding pairs of bytes which occur frequently and substitutes the pair that appears the most with a new id.
This process is then repeated a number of times, resulting in a lossless compression of the bytes.

First a mapping from pairs of bytes to ids is learned by training the encoder on some text.
Then that mapping can be used to encode any bytes into tokens and decode tokens that were encoded using that same mapping.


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
In this case, training refers to building a mapping of pairs to ids.
This can be done by looping over some text, finding the most frequently occuring pairs and replacing them with an id.
If we keep track of which pairs were replaced with ids, then we have a mapping from pairs to ids.

Then whenever we want to encode some new text, we convert it to bytes and loop over the pairs of bytes looking for pairs that map to ids based on our learned mapping.

## Encoding
Coming Soon

## Decoding
Coming Soon
