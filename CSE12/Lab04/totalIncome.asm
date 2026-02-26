# totalIncome finds the total income from the file
# arguments:
#	a0 contains a pointer to the array of record pointer pairs 
#      location (0x10040000 in our example) 
#      Note your code MUST handle any address value
#	a1: the number of records in the file
# return value:
#    a0: will return the total income 
#        by adding up all the record incomes.
#
# Consider whether this is a leaf or nested function
# Consider what registers you may have to save and restore
# What type of register is best to use and why.
# This function must make calls to the input_from_record function.

# You must make function calls to income_from_record 
# in a loop to obtain the various incomes from your code. 
# This assembly program along with: income_from_record.asm,
#   maxIncome.asm and minIncome.asm all gets
# gets included from lab4_testbench_rev#.asm so 
# reference to label income_from_record is available 
# for your code to use from this file.
# All labels used across all these files should be made unique
# since all the files are included into one file.

# A question for you: Is this a nested or a leaf function?
# Optimize register spills accordingly.

totalIncome:
	bnez a1, totalIncome_fileNotEmpty ###F### totalIncome function
	li a0, 0 # if a1 is 0 return 0 for the total income 
	ret

totalIncome_fileNotEmpty:
	mv s5,s1 
	mv s6,s4
	addi sp, sp, -8
	sw ra, 4(sp)
	sw s7, 0(sp)
	li t3, 58
	li s7, 0
	topProgram:
	jal income_from_record
	#print_Int(a0)
	#print_character(t3)
	add s7, s7, a0
	#print_Int(s7)
	#print_character(t3)
	addi s5,s5,-1 
	addi s6,s6,8
	bgtz s5, topProgram
	addi a0, s7, 0
	lw ra, 4(sp)
	lw s7, 0(sp)
	addi sp, sp, 8
	
    	

#------ End your  coding  here! ----------------------------
    ret   # PC = ra

