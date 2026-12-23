# TinyPy on KolibriOS64
def factorial(n):
    if n < 2:
        return 1
    return n * factorial(n-1)

print("Hello from TinyPy")
for n in range(1, 7):
    print(n, factorial(n))
