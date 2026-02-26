length_of_file:
# This student provided function will find length of data 
# read from file the data file (number of characters stored
# in the buffer). Note that this can be found by looking for
# the first null character, i.e. 0x00.
# 
# Parameters: 
#   a1 = bufferAdress holding the file data
#        This is in the data segment called MMIO.
# The length of the text file will have to be returned in
# register a0
#
# Note If you write no code below, the function as is
# will just returns a length of 0 in a0, and nothing else
# will work.

    li a0, 0  # Your code will replace 0 value in a0. 
#--------------- Start your code here ---------------------
bytecounter9000:
	addi sp, sp, -8
	sw a1, 4(sp)
	sw s5, 0(sp)
	#a1, byte address
	#s5, character confirmation
	#a0, counter
	
	ByteIteration:
		lb s5, 0(a1)
		addi a1, a1, 1
		beq s5, zero, stoppu
		addi a0, a0, 1
		j ByteIteration
	stoppu:
		lw a1, 4(sp)
		lw s5, 0(sp)
		addi sp, sp, 8
		
	
	
#---------------- End your code here ----------------------
	ret
############## End of length_of_file#######################
