# music-systems-programming-final-project
 
## Instructions

Write a program for mixing soundfiles, with the following basic characteristics:

Accepting any soundfile (major) formats supported by libsndfile.
Accepting only matching sampling rate values for all inputs (print an error message otherwise)
Producing stereo files from mono and/or stereo input files; mono files should be panned, stereo files are mixed as they are. A minimum of two input files is required for this.
A mix gain should be set for each soundfile
Notes:

The program can optionally be made to take more than two input files (two is obviously the minimum). A desirable format is to take any number of input soundfiles.
The student should decide on the user input method: command-line parameters, interactive, etc.. The minimum parameters for each input file are:
<ol>  
<li>filename </li>
<li>gain </li>
<li>pan (for mono inputs, ignored for stereo inputs). </li>
</ol>

One suggestion is to use a text file user input with mix instructions. The mixfile should contain a list of files to be mixed, with their start times (in secs) , gain and pan positions (if mono, ignored if stereo), accepting comments in the form of lines starting with a hash sign (‘#’). Here’s an example of what it could look like:
* \# lines starting with ‘#’ are comments 
* \# filename start-time gain pan(-1 to 1) 
myfile.wav 0.25 0.9
mymono.aif 1.0 0.5 -0.5
myster.au 3.2 1.0

In the example above, we have a mixfile that will take three files of different formats, mix them together at the required start times with their specific gain values, panning the mono file halfway the centre position and the left speaker.
Note that the first soundfile in the example only starts 0.25 secs after the beginning of the file, so the first 250 msecs of the output will be silent.
More features/flexibility beyond the basic form will be awarded extra marks.