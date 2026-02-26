	
	    #
	    # The income_from_record function must return the numerical 
	    # (binary value) of corresponding to the income from a 
	    # specific record e.g. for record 
	    # "Microsoft,34\r\n",it should return an integer value
	    # of 34 in a0
	    #
	    # argument: a0 passed to income_from_record contains 
	    # the address that points to the second pointers in 
	    # the array of pointer pairs.  
	    # e.g. for above example above it will point at the "3"
	    # byte address.
	    #
	    # For more details look at how this gets invoked look
	    # at the test bench call.
	    #
	    # Also look at the file: income_from_record_ideas_asm
	    # for ideas about how to code this.
	    # ...	
		# Note if you do not edit this code it just returns 0 :(
	#------------- Modify this with your code! --------------	
	income_from_record:
		li a0, 0 # REPLACE THIS LINE WITH CODE THAT WORKS 
		.eqv CR 13
		li t2, 1
	    	li t1, CR
	    	li t4, 1
	    	li t5, 10
	    	li t6, 10
	    	
	    	#if this is first iter, s6+4
	    	#take the word and iterate off of it and find the value 
	    	#one register to load from s6
	    	#one register to load from the value at s6
	    	#iterate until CR
	    	addi sp, sp -20
	    	sw s11, 16(sp)
	    	sw s2, 12(sp)#location of pointer original
	    	sw s3, 8(sp)#counter?
	    	sw s9, 4(sp)
	    	sw s10, 0(sp)
	    
	    	li s9, 0
	    	li s11, 0
	    	#frieren
	    	
	    	
	    	
	    	beq s4, s6, firstCaseInitialize
	    	j startPoint
	    	firstCaseInitialize:
	    		addi s6, s6, 4
	    	startPoint:
	    	
	 	lw s2, 0(s6)
	 	beq s5, t2, condition
	 	lw s10, 4(s6)
	 	sub s10, s10, s2
	 	addi s10, s10, -2
	 	j MainLoop
	 	condition:
	 	li s10, 0
	 	lastRecordCharCounter:
	 		
	 		lbu s3, 0(s2)
	 		beq s3, t1, SecondaryMainLoop
	    		addi s2, s2, 1
	    		addi s10, s10, 1
	    		j lastRecordCharCounter
	    		
	    	SecondaryMainLoop:
	    		lw s2, 0(s6) 
	 	MainLoop:
	 		lbu s3, 0(s2)
	 		beq s3, t1, stop
	 		addi s3, s3, -48
	 		
	    		addi s9, s3, 0
	    		j multFunc
	    		returner:
	    		addi s2, s2, 1
	    		j MainLoop
	    		
	    	multFunc:
	    	#t3 is the final digit value we add to a0
	    	#s9 is the digit
	    	#t5 is permanently 10
	    	#t4 is the "power of ten"
	    	#s10 is the position of the digit in the number 
	    		power:
	    			beq t4, s10, cont2
	    			mul t5, t5, t6
	    			addi t4, t4, 1
	    			j power
	    		#cont:
			#li t5, 1
			cont2:
	    		mul s9, s9, t5
	    		li t5, 10
	    		#print_Int(s9)
	    		#print_character(t3)
	    		div s9, s9, t6
	    		add s11, s11, s9
	    		
	    		addi s10, s10, -1 
	    		li s9, 0
	    		li t4, 1
	    		j returner
	    	stop:
	    		
	    		addi a0, s11, 0
	    		#print_Int(s10)
	    		lw s11, 16(sp)
	    		lw s2, 12(sp)
	    		lw s3, 8(sp)
	    		lw s9, 4(sp)
	    		lw s10, 0(sp)
	    		addi sp, sp, 20
	#------------- End your  coding  here! -------------------
		ret
	############## end of income_from_record #################
	
