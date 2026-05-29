### Byte-Pair Encoding

## Overview
Byte-Pair Encoding is an algorithm commonly used for text compression and for tokenizing text used for training/inference on large language models (LLMS).

The way it works is pretty simple.
It looks at a string of text and finds commonly occuring pairs. The pair which occurs most commonly is substituted for a new symbol. Then it repeats this process for a designated number of times.

#### Example from Wikipedia (https://en.wikipedia.org/wiki/Byte-pair_encoding)

Given some data:
  
  ``aaabdaaabac``

The pair "aa" occurs four times. We replace it with some symbol 'Z'

  ``ZabdZabac,  where Z=aa``

Now the pair "ab" occurs most commonly. Replace it with 'Y'

  ``ZYdZYac,  where Z=aa, Y=ab``

"ZY" can be replaced with 'X'

  ``XdXac,  where Z=aa, Y=ab, X=ZY``

In this way, the algorithm achieves lossless compression since we can go back to the original data by using the vocabulary we built `(i.e. Z=aa, Y=ab, X=ZY)`
