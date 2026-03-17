import pygame
import physics

start_position = physics.Vector2D(10,0)
start_velocity = physics.Vector2D(0,4.3)

PATH_COLOR = (128, 128, 128)
ORBITER_COLOR = (255, 255, 255)
MAX_PATH_LENGTH = 10**4
pygame.init()
root = pygame.display.set_mode((800, 600))
orbit = physics.Orbit(start_position, start_velocity)
run = True
clock = pygame.time.Clock()
font = pygame.font.Font(pygame.font.get_default_font(), 30)
pygame.display.set_caption("Orbital Simulation")

def convert(vector: physics.Vector2D):
    if isinstance(vector, tuple):
        vector = physics.Vector2D(*vector)
    return vector.x + pygame.display.get_window_size()[0]/2, vector.y + pygame.display.get_window_size()[1]/2

def draw_vector(vector: physics.Vector2D, position: physics.Vector2D, color):
    pygame.draw.line(root, color, convert(position.literal()), convert((vector+position).literal()))

path = []

while run:
    root.fill((0,0,0))
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            run = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_w:
                orbit.orbiter.radial(0.05)
            elif event.key == pygame.K_s:
                orbit.orbiter.radial(-0.05)
            if event.key == pygame.K_a:
                orbit.orbiter.intrack(-0.01)
            elif event.key == pygame.K_d:
                orbit.orbiter.intrack(0.01)
    pygame.draw.circle(root, ORBITER_COLOR, convert(orbit.gravity.position) ,3)
    for point in path:
        pygame.draw.circle(root, PATH_COLOR, point,1)
    pygame.draw.circle(root, ORBITER_COLOR, convert(orbit.orbiter.position) ,3)
    draw_vector(orbit.orbiter.velocity*100, orbit.orbiter.position, (255, 255, 0))
    draw_vector(orbit.gravity.get_g(orbit.orbiter.position)*10000, orbit.orbiter.position, (0, 255, 0))

    r = (orbit.orbiter.position - orbit.gravity.position).length()
    v = orbit.orbiter.velocity.length()
    kinetic = 0.5 * v**2 * 1000
    potential = -orbit.gravity.strength / r * 1000

    stats=font.render(f"{int(kinetic)} {int(potential)} {int(kinetic+potential)}", True, ORBITER_COLOR)
    #pygame.draw.rect(root, (0, 0, 0), (0,0,800,30))
    root.blit(stats,(0,0))


    pygame.display.flip()
    orbit.update()
    path.append(convert(orbit.orbiter.position))
    #if len(path) > MAX_PATH_LENGTH:
    #    path.pop(0)
    #clock.tick(1000)