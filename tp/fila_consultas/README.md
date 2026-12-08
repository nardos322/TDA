# A. Fila de Consultas

**Técnica:** Greedy (algoritmo goloso)  
**Lenguaje:** C++  
**Complejidad temporal:** $O(n\log n)$

## 1. Enunciado

Es semana de entrega del TP de Algoritmos y Estructuras de Datos III, y la fila para consultas está llena. Feli, una de las ayudantes, quiere que la menor cantidad posible de alumnos se vaya frustrada.

Hay $n$ alumnos esperando para consultar. Para cada alumno $i$ se conoce el tiempo $t_i$ que dura su consulta. Un alumno se frustra si su tiempo de espera es estrictamente mayor que la duración de su propia consulta.

El tiempo de espera de un alumno es la suma de las duraciones de las consultas de todos los alumnos que están delante suyo en la fila.

Feli puede reordenar la fila arbitrariamente. Se desea determinar la máxima cantidad de alumnos no frustrados que se puede obtener.

### Entrada

- Un entero $n$ ($1\leq n\leq 10^5$), que representa la cantidad de alumnos.
- Una secuencia de $n$ enteros $t_1,t_2,\ldots,t_n$ ($1\leq t_i\leq 10^9$), que representan las duraciones de las consultas.

### Salida

Un único entero: la máxima cantidad de alumnos no frustrados.

**Límites:** 1 segundo de ejecución y 256 MB de memoria.

### Ejemplo

Entrada:

```text
5
15 2 1 5 3
```

Salida:

```text
4
```

El enunciado propone el orden $(1,2,3,5,15)$, en el que solamente se frustra el alumno cuya consulta dura 5 unidades de tiempo.

## 2. Modelado matemático

### Datos de entrada

Sea $T=(t_1,t_2,\ldots,t_n)$ la secuencia de duraciones, donde $t_i$ es el tiempo de consulta del alumno $i$.

### Espacio de soluciones factibles

Como podemos reordenar la fila arbitrariamente, una solución factible es una permutación de los identificadores de los alumnos:

$$
\pi=(\pi_1,\pi_2,\ldots,\pi_n)\in S_n
$$

donde $S_n$ es el conjunto de todas las permutaciones de $\{1,\ldots,n\}$.

El elemento $\pi_i$ identifica al alumno ubicado en la posición $i$ de la fila y $t_{\pi_i}$ representa la duración de su consulta. Se permutan identificadores, y no necesariamente valores distintos, porque dos alumnos pueden tener consultas de igual duración.

### Tiempo de espera

Para una permutación $\pi$, definimos el tiempo de espera del alumno ubicado en la posición $i$ como:

$$
W_\pi(i)=\sum_{j=1}^{i-1}t_{\pi_j}
$$

En particular, $W_\pi(1)=0$.

El alumno no se frustra si y solo si:

$$
W_\pi(i)\leq t_{\pi_i}
$$

Esta condición determina la contribución del alumno a la función objetivo; no es una restricción sobre la factibilidad de la fila completa.

### Función objetivo

Definimos la función indicadora:

$$
g_\pi(i)=
\begin{cases}
1 & \text{si } W_\pi(i)\leq t_{\pi_i},\\
0 & \text{en otro caso}.
\end{cases}
$$

La cantidad de alumnos no frustrados para un orden $\pi$ es:

$$
f(\pi)=\sum_{i=1}^{n}g_\pi(i)
$$

Por lo tanto, el problema de optimización consiste en calcular:

$$
\boxed{\max_{\pi\in S_n}f(\pi)}
$$

El problema solicita el valor óptimo, no la permutación que lo alcanza.

## 3. Diseño de la solución Greedy

Ordenar toda la fila de menor a mayor duración no basta: un alumno que ya se frustraría puede incrementar innecesariamente la espera de los alumnos posteriores.

La idea es construir primero una secuencia $S$ de alumnos no frustrados y dejar para el final a los alumnos descartados, representados por una secuencia $D$.

Sea $W$ el tiempo acumulado de las consultas de los alumnos de $S$:

$$
W=\sum_{a\in S}t_a
$$

- **Conjunto de candidatos:** alumnos todavía no evaluados.
- **Solución parcial:** secuencia $S$ de alumnos no frustrados.
- **Criterio de selección:** considerar los candidatos en orden creciente de duración.
- **Criterio de factibilidad de la solución parcial:** incorporar al candidato $i$ únicamente si $W\leq t_i$.
- **Función objetivo:** maximizar la cantidad de alumnos seleccionados, $|S|$.

Si un candidato cumple la condición, se incorpora a $S$ y se actualiza $W\gets W+t_i$. En caso contrario, se lo reserva para el final de la fila y no se modifica el acumulador.

La fila completa que construye esta estrategia es $\pi_G=S\oplus D$, donde $\oplus$ denota concatenación. No necesitamos almacenar estas secuencias, porque solamente se pide la cantidad de alumnos no frustrados.

### Pseudocódigo

```text
MaxNoFrustrados(T):
    espera ← 0
    count ← 0

    ordenar T de menor a mayor

    para cada t en T hacer
        si espera ≤ t entonces
            espera ← espera + t
            count ← count + 1
        fin si
    fin para

    retornar count
```

### Ejecución sobre el ejemplo

Luego de ordenar, tenemos $T=(1,2,3,5,15)$.

| Candidato | Espera previa | Decisión | Espera posterior | Count |
| ---: | ---: | :--- | ---: | ---: |
| 1 | 0 | Seleccionar | 1 | 1 |
| 2 | 1 | Seleccionar | 3 | 2 |
| 3 | 3 | Seleccionar | 6 | 3 |
| 5 | 6 | Descartar | 6 | 3 |
| 15 | 6 | Seleccionar | 21 | 4 |

La estrategia construye una fila con duraciones $(1,2,3,15,5)$ y devuelve 4. Es otra fila óptima, distinta de la que aparece en el enunciado.

## 4. Demostración de correctitud

**Proposición.** El algoritmo goloso devuelve la máxima cantidad posible de alumnos no frustrados.

### Observación 1: podemos ubicar los alumnos no frustrados al comienzo

Dada una fila óptima, trasladamos al final a los alumnos frustrados, conservando el orden relativo de los no frustrados. Esto no aumenta el tiempo de espera de ninguno de los alumnos no frustrados, por lo que todos siguen cumpliendo su condición.

En consecuencia, existe una solución óptima cuyos alumnos no frustrados forman un prefijo de la fila.

### Observación 2: los alumnos de ese prefijo están ordenados por duración

En cualquier secuencia de alumnos no frustrados con duraciones $b_1,\ldots,b_k$, se cumple:

$$
b_i\geq \sum_{j=1}^{i-1}b_j\geq b_{i-1}
\qquad (2\leq i\leq k)
$$

Por lo tanto, sus duraciones están en orden no decreciente.

### Prueba por inducción (Greedy se mantiene por delante)

Sean $a_1\leq \cdots\leq a_n$ las duraciones ordenadas de todos los candidatos.

Sea $o_1<\cdots<o_k$ la secuencia de índices, dentro de este arreglo ordenado, correspondiente al prefijo no frustrado de una solución óptima. Podemos resolver los empates entre duraciones utilizando el orden de los índices sin cambiar la factibilidad.

Sean $g_1,g_2,\ldots$ los índices seleccionados por el algoritmo goloso. Demostraremos por inducción que, para todo $1\leq r\leq k$, el algoritmo selecciona al menos $r$ alumnos y:

$$
g_r\leq o_r
$$

**Caso base ($r=1$).** El algoritmo selecciona el primer candidato, pues la espera inicial es cero. Entonces $g_1=1\leq o_1$.

**Paso inductivo.** Supongamos que el algoritmo ya seleccionó $r$ alumnos y que $g_j\leq o_j$ para todo $1\leq j\leq r$, con $r<k$.

Como el arreglo está ordenado, $a_{g_j}\leq a_{o_j}$. Por lo tanto:

$$
\sum_{j=1}^{r}a_{g_j}
\leq
\sum_{j=1}^{r}a_{o_j}
\leq a_{o_{r+1}}
$$

La última desigualdad se cumple porque el siguiente alumno de la solución óptima no se frustra.

Además, $g_r\leq o_r<o_{r+1}$, por lo que el candidato de índice $o_{r+1}$ aún no fue evaluado al seleccionar al alumno $g_r$.

Así, el Greedy encontrará un candidato factible a más tardar al llegar a $o_{r+1}$. Por consiguiente:

$$
g_{r+1}\leq o_{r+1}
$$

Esto completa el paso inductivo.

Por inducción, el algoritmo selecciona al menos $k$ alumnos. Como todos los seleccionados son no frustrados y $k$ es el valor óptimo, no puede seleccionar más de $k$. Luego, devuelve exactamente $k$. $\square$

## 5. Análisis de complejidad

| Operación | Complejidad temporal |
| :--- | :--- |
| Inicialización | $O(1)$ |
| Ordenamiento de las duraciones | $O(n\log n)$ |
| Recorrido de los candidatos | $O(n)$ |
| Retorno del resultado | $O(1)$ |

La complejidad temporal total es:

$$
O(n\log n)+O(n)=\boxed{O(n\log n)}
$$

Se utilizan $O(1)$ variables auxiliares durante el recorrido. El arreglo de entrada requiere $O(n)$ espacio; el espacio auxiliar del ordenamiento depende de la implementación utilizada.

Con $n\leq 10^5$, la solución tiene un orden de complejidad adecuado para las restricciones del problema.
