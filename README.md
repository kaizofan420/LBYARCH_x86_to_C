# LBYARCH_x86_to_C MP
Submitted by Luzzia Dorothy G. Magno	S30C  

## I. Comparison and Analysis  
The C and x86-64 kernels were tested on three different vector sizes: 2<sup>20</sup>, 2<sup>24</sup>, and 2<sup>28</sup> (2<sup>30</sup> is impossible due to memory constraints). 
All 20 runs were executed and the average execution time was recorded for both the C and x86-64 kernels. Upon looking at the results, both kernels
produced the same result. The difference is in the execution time. The Debug is slower than the Release build for both kernels because there is 
no optimization happening in the Debug.  

In comparing both kernels, The C kernel is slower than the x86-64 kernel is because the C kernel uses a for loop to iterate through the 
vector, while the x86-64 kernel uses SIMD instructions to process multiple elements at once. This allows the x86-64 kernel to 
take advantage of the parallelism offered by modern CPUs, resulting in faster execution times.

Here is a comparison table:  

| Vector Size | C Time in Debug (avg) | x86-64 Time in Debug (avg) | C Time in Release (avg) | x86-64 Time in Release (avg) | Speedup (Debug) | Speedup (Release) |
|-------------|------------------------|----------------------------|--------------------------|------------------------------|-----------------|-------------------|
| 2^20 (n = 1,048,576) | 0.004385 sec | 0.002140 sec | 0.001923 sec | 0.002017 sec | 2.05x | 0.95x |
| 2^24 (n = 16,777,216) | 0.054153 sec | 0.022426 sec | 0.026007 sec | 0.023266 sec | 2.41x | 1.12x |
| 2^28 (n = 268,435,456) | 0.806814 sec | 0.415467 sec | 0.756760 sec | 0.471561 sec | 1.94x | 1.60x |

## II. Debug Output  
![Debug Output](images/debug_output.png)
## III. Release Output  
![Release Output](images/release_output.png)
## IV. Video  
Link: [demo video](https://drive.google.com/file/d/16TiOErluX_yXjmG12L4ncCd98nCzWzZQ/view?usp=sharing)
