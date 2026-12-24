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
In this case, training refers to building a mapping table of pairs to ids.
This can be done by looping over bytes, finding the most frequently occuring pairs and replacing them with an id.
If every time we replace a pair with an id we keep track of it in a table, then we have a lookup table that maps pairs to ids.

## Encoding and Decoding
Since we have a table that maps pairs to ids we can easily encode bytes or decode tokens.
For example, text can be encoded by following these steps:
1. convert text to bytes
2. iterate over pairs of bytes
3. if a pair has a mapping in the table replace it with the id

This process results in tokenization of the text.

To decode the tokens, we can follow a similar process:
1. iterate over tokens 
2. if a token has a mapping in the replace it with the pair

From decoding, we achieve the original text. 
Therefore, byte-pair encoding is a lossless compression/tokenization algorithm.

## On LLMs
Large language models are trained on text from books, articles, forums, etc.
However, they aren't trained on raw text since this would be an enourmous amount of data which would require more compute, more time, and more energy.
Instead, LLMs are trained on tokens most commonly obtained from encoding text using byte-pair encoding.
Then upon inference the tokens that the LLM generates are decoded into human readable text.

## Conclusion
Byte-pair encoding is a relatively simple algorithm that has various implications in the real world.
One of the reasons I find it so captivating is because of it's ability to mold to different use cases while maintaining this simplicity. 

For future work, I'd like to expand on this algorithm and record it's efficiency for text file compression. 
