#include <stdio.h>
#include <string.h>
#include <glew.h>
#include <glfw3.h>

//agregamos #include <stdlib.h> //para usar rand(), RAND_MAX y srand()
#include <stdlib.h>
#include <time.h>  //para usar time()

//Dimensiones de la ventana
const int WIDTH = 800, HEIGHT = 800;
GLuint VAO, VBO, shader;

//LENGUAJE DE SHADER (SOMBRAS) GLSL
//Vertex Shader
//recibir color, salida Vcolor
static const char* vShader = "						\n\
#version 330										\n\
layout (location =0) in vec3 pos;					\n\
void main()											\n\
{													\n\
gl_Position=vec4(pos.x,pos.y,pos.z,1.0f); 			\n\
}";

//Fragment Shader
//recibir Vcolor y dar de salida color
static const char* fShader = "						\n\
#version 330										\n\
out vec4 color;										\n\
void main()											\n\
{													\n\
	color = vec4(0.5f, 0.0f, 0.5f, 1.0f);	 			\n\
}";

void CrearTriangulo()
{
	GLfloat vertices[] = {
		// LETRA G
	// ==========================================
	// Barra Vertical Izquierda (2 triángulos)
	-0.95f,  0.95f, 0.0f,  -0.85f,  0.95f, 0.0f,  -0.95f,  0.45f, 0.0f,
	-0.85f,  0.95f, 0.0f,  -0.85f,  0.45f, 0.0f,  -0.95f,  0.45f, 0.0f,

	// Techo / Barra Superior (2 triángulos)
	-0.85f,  0.95f, 0.0f,  -0.55f,  0.95f, 0.0f,  -0.85f,  0.85f, 0.0f,
	-0.55f,  0.95f, 0.0f,  -0.55f,  0.85f, 0.0f,  -0.85f,  0.85f, 0.0f,

	// Base / Barra Inferior (2 triángulos)
	-0.85f,  0.55f, 0.0f,  -0.65f,  0.55f, 0.0f,  -0.85f,  0.45f, 0.0f,
	-0.65f,  0.55f, 0.0f,  -0.65f,  0.45f, 0.0f,  -0.85f,  0.45f, 0.0f,

	// Espuela / Barra Vertical Corta Derecha (2 triángulos)
	-0.65f,  0.65f, 0.0f,  -0.55f,  0.65f, 0.0f,  -0.65f,  0.45f, 0.0f,
	-0.55f,  0.65f, 0.0f,  -0.55f,  0.45f, 0.0f,  -0.65f,  0.45f, 0.0f,

	// Centro / Entrada Horizontal (2 triángulos)
	-0.75f,  0.75f, 0.0f,  -0.45f,  0.75f, 0.0f,  -0.75f,  0.65f, 0.0f,
	-0.45f,  0.75f, 0.0f,  -0.45f,  0.65f, 0.0f,  -0.75f,  0.65f, 0.0f,


		// LETRA A
	// ==========================================
	// Trazo Diagonal Izquierdo (2 triángulos)
	-0.75f, -0.45f, 0.0f,  -0.70f, -0.45f, 0.0f,  -0.95f, -0.95f, 0.0f,
	-0.70f, -0.45f, 0.0f,  -0.85f, -0.95f, 0.0f,  -0.95f, -0.95f, 0.0f,

	// Trazo Diagonal Derecho (2 triángulos)
	-0.75f, -0.45f, 0.0f,  -0.70f, -0.45f, 0.0f,  -0.65f, -0.95f, 0.0f,
	-0.70f, -0.45f, 0.0f,  -0.55f, -0.95f, 0.0f,  -0.65f, -0.95f, 0.0f,

	// Barra Horizontal Central (2 triángulos)
	-0.85f, -0.70f, 0.0f,  -0.65f, -0.70f, 0.0f,  -0.85f, -0.78f, 0.0f,
	-0.65f, -0.70f, 0.0f,  -0.65f, -0.78f, 0.0f,  -0.85f, -0.78f, 0.0f,


		//LETRA E
	// ==========================================
	// Barra Vertical Izquierda (2 triángulos)
	0.55f,  0.95f, 0.0f,   0.65f,  0.95f, 0.0f,   0.55f,  0.45f, 0.0f,
	0.65f,  0.95f, 0.0f,   0.65f,  0.45f, 0.0f,   0.55f,  0.45f, 0.0f,

	// Barra Superior (2 triángulos)
	0.65f,  0.95f, 0.0f,   0.95f,  0.95f, 0.0f,   0.65f,  0.85f, 0.0f,
	0.95f,  0.95f, 0.0f,   0.95f,  0.85f, 0.0f,   0.65f,  0.85f, 0.0f,

	// Barra Central (2 triángulos)
	0.65f,  0.73f, 0.0f,   0.95f,  0.73f, 0.0f,   0.65f,  0.65f, 0.0f,
	0.95f,  0.73f, 0.0f,   0.95f,  0.65f, 0.0f,   0.65f,  0.65f, 0.0f,

	// Barra Inferior (2 triángulos)
	0.65f,  0.55f, 0.0f,   0.95f,  0.55f, 0.0f,   0.65f,  0.45f, 0.0f,
	0.95f,  0.55f, 0.0f,   0.95f,  0.45f, 0.0f,   0.65f,  0.45f, 0.0f
	};
	glGenVertexArrays(1, &VAO); //generar 1 VAO
	glBindVertexArray(VAO);//asignar VAO

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); //pasarle los datos al VBO asignando tamano, los datos y en este caso es estático pues no se modificarán los valores

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GL_FLOAT), (GLvoid*)0);//Stride en caso de haber datos de color por ejemplo, es saltar cierta cantidad de datos
	glEnableVertexAttribArray(0);
	//agregar valores a vèrtices y luego declarar un nuevo vertexAttribPointer
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

}

void AddShader(GLuint theProgram, const char* shaderCode, GLenum shaderType) //Función para agregar los shaders a la tarjeta gráfica//the Program recibe los datos de theShader

{
	GLuint theShader = glCreateShader(shaderType);//theShader es un shader que se crea de acuerdo al tipo de shader: vertex o fragment
	const GLchar* theCode[1];
	theCode[0] = shaderCode;//shaderCode es el texto que se le pasa a theCode
	GLint codeLength[1];
	codeLength[0] = static_cast<GLint>(strlen(shaderCode));//longitud del texto
	glShaderSource(theShader, 1, theCode, codeLength);//Se le asigna al shader el código
	glCompileShader(theShader);//Se comila el shader
	GLint result = 0;
	GLchar eLog[1024] = { 0 };
	//verificaciones y prevención de errores
	glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(theShader, sizeof(eLog), NULL, eLog);
		printf("EL error al compilar el shader %d es: %s \n", shaderType, eLog);
		return;
	}
	glAttachShader(theProgram, theShader);//Si no hubo problemas se asigna el shader a theProgram el cual asigna el código a la tarjeta gráfica
}

void CompileShaders() {
	shader = glCreateProgram(); //se crea un programa
	if (!shader)
	{
		printf("Error creando el shader");
		return;
	}
	AddShader(shader, vShader, GL_VERTEX_SHADER);//Agregar vertex shader
	AddShader(shader, fShader, GL_FRAGMENT_SHADER);//Agregar fragment shader
	//Para terminar de linkear el programa y ver que no tengamos errores
	GLint result = 0;
	GLchar eLog[1024] = { 0 };
	glLinkProgram(shader);//se linkean los shaders a la tarjeta gráfica
	//verificaciones y prevención de errores
	glGetProgramiv(shader, GL_LINK_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("EL error al linkear es: %s \n", eLog);
		return;
	}
	glValidateProgram(shader);
	glGetProgramiv(shader, GL_VALIDATE_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
		printf("EL error al validar es: %s \n", eLog);
		return;
	}

}

/** ACTIVIDADES DEL REPORTE* 1.- Ventana cambia el color de fondo de forma random tomando rango de colores RGB y con una periodicidad de 2 segundos.	  (Verificar que al ejecutar el programa varias veces el orden de los colores si lo vean aleatorio y no siempre los mismos)* 2.- 3 letras iniciales de sus nombres creadas a partir de triángulos, todas las letras son del mismo color.	Los dos ejercicios se muestran de forma simultanea y están en el mismo main*/

int main()
{
	//Inicialización de GLFW
	if (!glfwInit())
	{
		printf("Falló inicializar GLFW");
		glfwTerminate();
		return 1;
	}

	// Inicializar la semilla aleatoria usando el reloj del sistema
	srand(static_cast<unsigned int>(time(NULL)));

	// Variables para almacenar el color RGB activo
	float r = 0.0f, g = 0.0f, b = 0.0f;

	// Marca de tiempo para controlar los 2 segundos
	double tiempoUltimoCambio = 0.0;

	//****  LAS SIGUIENTES 4 LÍNEAS SE COMENTAN EN DADO CASO DE QUE AL USUARIO NO LE FUNCIONE LA VENTANA Y PUEDA CONOCER LA VERSIÓN DE OPENGL QUE TIENE ****/

	//Asignando variables de GLFW y propiedades de ventana
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//para solo usar el core profile de OpenGL y no tener retrocompatibilidad
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	//CREAR VENTANA
	GLFWwindow* mainWindow = glfwCreateWindow(WIDTH, HEIGHT, "Primer ventana", NULL, NULL);

	if (!mainWindow)
	{
		printf("Fallo en crearse la ventana con GLFW");
		glfwTerminate();
		return 1;
	}
	//Obtener tamaño de Buffer
	int BufferWidth, BufferHeight;
	glfwGetFramebufferSize(mainWindow, &BufferWidth, &BufferHeight);

	//asignar el contexto
	glfwMakeContextCurrent(mainWindow);

	//permitir nuevas extensiones
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		printf("Falló inicialización de GLEW");
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}

	// Asignar valores de la ventana y coordenadas
	//Asignar Viewport
	glViewport(0, 0, BufferWidth, BufferHeight);

	//Llamada a las funciones creadas antes del main
	CrearTriangulo();
	CompileShaders();

	//Loop mientras no se cierra la ventana
	while (!glfwWindowShouldClose(mainWindow))
	{
		//Recibir eventos del usuario
		glfwPollEvents();

		//Limpiar la ventana
		//glClearColor(0.0f,0.0f,0.0f,1.0f);
		//comentamos esta zona ya que esta linea se encarga de poner la pantalla en negro

		// Generamos la variable que va a estar capturando el tiempo 
		double tiempoActual = glfwGetTime();

		// a partir de aqui generamos un if para poder determinar si ya pasaron los 2 segundos 
		//
		if (tiempoActual - tiempoUltimoCambio >= 2.0)
		{
			// Generar nuevos valores flotantes entre 0.0f y 1.0f
			r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			g = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			b = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

			// Actualizamos el reloj para contar los próximos 2 segundos
			tiempoUltimoCambio = tiempoActual;
		}

		// Pintar el fondo con el color generado
		glClearColor(r, g, b, 1.0f);

		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shader);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 72);
		glBindVertexArray(0);

		glUseProgram(0);

		glfwSwapBuffers(mainWindow);

		//NO ESCRIBIR NINGUNA LÍNEA DESPUÉS DE glfwSwapBuffers(mainWindow); 
	}

	return 0;
}