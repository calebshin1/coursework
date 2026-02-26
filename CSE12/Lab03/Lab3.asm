.include "macros_rv32_rev1.asm"
# Created By: Shin, Caleb
# 	casushin
# 	7 March 2025
#
# Assignment: Lab 3: RARS Introduction
# 	CSE 12, Computer Systems and Assembly Language
# 	UC Santa Cruz, Winter 2024
#
#D Description: Depending on the user input, this program makes a pyramid using asterisks, and with an infill of 0's 
.data
	.eqv LF,     10    # "\n"    # NEWLINE
	.eqv ZERO,   48    # "0" 
	.eqv DOLLAR, 36    # "$" 
	.eqv BLANK,  32    # ASCII value for a space 
	
	prompt:      .asciz "Enter the height of the pattern (must be greater than 0):"
	invalidMsg:  .asciz "Invalid Entry!"
	newLine:     .asciz "\n"
	dollar:      .asciz "$"
	blankspace:  .asciz " "
	star: .asciz "*"
	star_dollar: .asciz  "*$"
	outputMsg:   .asciz " display pattern saved to lab3_output.txt "
	filename:    .asciz "lab3_output.txt"
	Zero:        .asciz "0"
	
.text
	file_open_for_write_append(filename)
	#a0 now contaimns the file descriptor (i.e. ID no.)
	#save to t6 register
	addi t6, a0, 0
	
	initialise_buffer_counter
	
	#for utilsing macro write_char_to_buffer_immed here are tips:
	#0x2a is the ASCI code input for star(*)
	#0x24 is the ASCI code input for dollar($)
	#0x30  is the ASCI code input for  the character '0'
	#0x0a  is the ASCI code input for  newLine (/n)
	
	# ONLY USE registers s0-s11. Only Use register a0 to a7 to pass 
    #    or receive parameters from macros.
    #
	# START WRITING YOUR CODE FROM THIS LINE ONWARDS
    # Replace the example code below with yours.

	#................ your code starts here..........................................................#
	.eqv ZERO 48
	.macro print(%string,%char,%x) #i made a macro that prints a string x times, sort of like in python how we can do print(str*x). 
		li a5, 0
		j checky
		Loop:
			li a7,4  
			la a0, %string
			ecall  
			write_char_to_buffer_immed(%char)
			addi a5, a5, 1
		checky:
			blt a5, %x, Loop
	.end_macro
	print_str(prompt)
	read_n(s2)  #read typed value into s0

	bgtz s2, if #jumping/branching down to "if" branch
	blez s2, else #jumping/branching down to "else" branch
	if: #continue with the loop
		li s4, 0
		li s1, 0
		li s10, 1
		mainLoop:
			sub s1, s2, s4
			sub s1, s2, s1
			addi s5, s2, -1
			addi s9, s1, 2
			sub s9, s2, s9
			print(blankspace,BLANK,s1)
			beqz s4, if2
			beq s4, s5, elif
			j else2
			if2:
				print(dollar,DOLLAR,s2)
				addi s4, s4, 1
				j checkLoop
			elif:
				print(dollar,DOLLAR,s10)
				addi s4, s4, 1
				j checkLoop
			else2:
				print(dollar,DOLLAR,s10)
				print(Zero,ZERO,s9)
				print(dollar,DOLLAR,s10)
				addi s4, s4, 1
				j checkLoop	
		checkLoop:
			print_str(newLine)
			write_char_to_buffer_immed(LF)
			blt s4, s2, mainLoop
			j Exit
			
	else: #error message, check again for error
		print_str(invalidMsg) #say that this s0 is not correct
		print_str(newLine)
		li s2, 0  #clear s0 for next entry
		
		print_str(prompt) #prompt the user again
		read_n(s2)
		bgtz s2, if
		blez s2, else
	#................ your code ends here..........................................................#
	
	#END YOUR CODE ABOVE THIS COMMENT
	#Don't change anything below this comment!
Exit:	
	#write null character to end of file
	write_char_to_buffer_immed(0x00)
	
	#write file buffer to file
	li t0, 0x10040008
	li t2, 0x10040000
	fileWrite(t6, t0, t2)
	addi t5, a0, 0
	
	print_str(newLine)
	print_str(outputMsg)
	
	exit
	
	
