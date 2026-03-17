import math

class Vector2D:
    def __init__(self, x: float = 0, y: float = 0):
        self.x = x
        self.y = y
    def length(self) -> float:
        return (self.x**2+self.y**2)**0.5
    def __add__(self, other):
        return Vector2D(self.x+other.x, self.y+other.y)
    def __mul__(self, other):
        if not isinstance(other, Vector2D):    
            return Vector2D(self.x*other, self.y*other)
        else:
            return self.x*other.x+self.y*other.y
    def cross(self, other):
        return self.x*other.y - self.y*other.x
    def __sub__(self, other):
        other: Vector2D=other*-1
        return self+other
    def __str__(self):
        return f"({self.x},{self.y})"
    def angle_with(self, other):
        if not isinstance(other, Vector2D):
            return 0
        c = self.cross(other)
        sin = c/(self.length()*other.length())
        return math.asin(sin)
    def literal(self):
        return self.x, self.y

class GravitationalField:
    def __init__(self):
        self.position: Vector2D = Vector2D(0, 0)
        self.strength: float = 100

    def get_g(self, pos: Vector2D) -> Vector2D:
        dxy: Vector2D = pos - self.position
        return dxy*(-self.strength/(dxy.length()**3))

class Orbiter:
    def __init__(self, pos: Vector2D, vel: Vector2D):
        if isinstance(pos, tuple):
            pos = Vector2D(*pos)
        if isinstance(vel, tuple):
            vel = Vector2D(*vel)
        self.position: Vector2D = pos
        self.velocity: Vector2D = vel
        self.acceleration: Vector2D = Vector2D(0, 0)
    def intrack(self, amount: float = 0.01):
        self.acceleration += (self.velocity*(1/self.velocity.length()))*amount
    def radial(self, amount: float = 0.01):
        self.acceleration += Vector2D(-self.velocity.y, self.velocity.x)*amount

class Orbit:
    def __init__(self, pos: Vector2D, vel: Vector2D):
        self.gravity: GravitationalField = GravitationalField()
        self.orbiter: Orbiter = Orbiter(pos, vel)
    
    def compute_dt(self):
        r = (self.orbiter.position - self.gravity.position).length()
        v = self.orbiter.velocity.length()

        g = self.gravity.get_g(self.orbiter.position)
        a = g.length()

        dt1 = 0.05 * r / max(v, 1e-6)
        dt2 = 0.1 * math.sqrt(r / a)

        return min(dt1, dt2, 0.5)

    def update(self):
        dt=self.compute_dt()
        self.orbiter.position += self.orbiter.velocity*dt + self.orbiter.acceleration*(0.5*(dt**2))
        new_acceleration = self.gravity.get_g(self.orbiter.position)
        self.orbiter.velocity += (self.orbiter.acceleration+new_acceleration)*(0.5*dt)
        self.orbiter.acceleration = new_acceleration