

===================== EJERCICIO #2 ===================== 


' Gambas module file

Public Sub Main()

   Dim Pregunta1, Pregunta2, Pregunta3, Pregunta4 As String
   Dim contador As Integer = 0




  ' Pregunta 1
  
   Print "¿De qué color es el cielo? Rojo o Azul"
   Input Pregunta1
   
   
  ' Respuesta 1 para la Pregunta 1
   
   If Pregunta1 = "Rojo" Then 
      contador = (contador + 1)
      
  ' Respuesta 2 para la Pregunta 1
      
   Else If Pregunta1 = "Azul" Then 
      contador = (contador - 1)
      
      
   Endif
   
   
    
     ' Pregunta 2
  
   Print "¿Tuntung sahur da risa? Si (Correcta) o No (Incorrecto)"
   Input Pregunta2
   
   
  ' Respuesta 1 para la Pregunta 1
   
   If Pregunta2 = "si" Then 
      contador = (contador + 1)
      
  ' Respuesta 2 para la Pregunta 1
      
   Else If Pregunta1 = "no" Then 
      contador = (contador - 1)
      
      
   Endif
   
   

   Print "Valor del contador: " & contador
   Wait 10

End


