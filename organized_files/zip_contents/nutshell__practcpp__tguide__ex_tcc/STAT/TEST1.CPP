inline complex operator + (const complex& oper1, 
			   const complex& oper2)
{
  return complex(oper1.real()      + oper2.real(), 
		 oper1.imaginary() + oper2.imaginary());
}

inline complex operator + (const complex& oper1, double oper2)
{
  return complex(oper1.real() + oper2, 
		 oper1.imaginary());
}
