//Práctica 2: índices, mesh, proyecciones, transformaciones geométricas
#include <stdio.h>
#include <string.h>
#include<cmath>
#include<vector>
#include <glew.h>
#include <glfw3.h>
//glm
#include<glm.hpp>
#include<gtc\matrix_transform.hpp>
#include<gtc\type_ptr.hpp>
//clases para dar orden y limpieza al código
#include"Mesh.h"
#include"Shader.h"
#include"Window.h"
//Dimensiones de la ventana
const float toRadians = 3.14159265f/180.0; //grados a radianes
Window mainWindow;
std::vector<Mesh*> meshList;
std::vector<MeshColor*> meshColorList;
std::vector<Shader>shaderList;
//Vertex Shader
static const char* vShader = "shaders/shader.vert";
static const char* fShader = "shaders/shader.frag";
static const char* vShaderColor = "shaders/shadercolor.vert";
static const char* fShaderColor = "shaders/shadercolor.frag";
//shaders nuevos se crearían acá
static const char* vShaderRojo = "shaders/shaderrojo.vert";
static const char* vShaderVerde = "shaders/shaderverde.vert";
static const char* vShaderAzul = "shaders/shaderazul.vert";
static const char* vShaderCafe = "shaders/shadercafe.vert";
static const char* vShaderMagenta = "shaders/shadermagenta.vert";
static const char* vShaderAmarillo = "shaders/shaderamarillo.vert";
static const char* vShaderNegro = "shaders/shadernegro.vert";

float angulo = 0.0f;

//color café/marrón en RGB : 0.478, 0.255, 0.067

using std::vector;

//Pirámide triangular regular
void CreaPiramide()
{
	unsigned int indices[] = { 
		0,1,2,
		1,3,2,
		3,0,2,
		1,0,3
		
	};
	GLfloat vertices[] = {
		-0.5f, -0.5f,0.0f,	//0
		0.5f,-0.5f,0.0f,	//1
		0.0f,0.5f, -0.25f,	//2
		0.0f,-0.5f,-0.5f,	//3

	};
	Mesh *piramidetriangular = new Mesh();
	piramidetriangular->CreateMesh(vertices, indices, 12, 12);
	meshList.push_back(piramidetriangular);
}

//función para crear pirámide cuadrangular unitaria
void CrearPiramideCuadrangular()
{
	unsigned int piramidecuadrangular_indices[] = {
		0,3,4,
		3,2,4,
		2,1,4,
		1,0,4,
		0,1,2,
		0,2,4

	};
	GLfloat piramidecuadrangular_vertices[] = {
		0.5f,-0.5f,0.5f,
		0.5f,-0.5f,-0.5f,
		-0.5f,-0.5f,-0.5f,
		-0.5f,-0.5f,0.5f,
		0.0f,0.5f,0.0f,
	};
	Mesh* piramide = new Mesh();
	piramide->CreateMesh(piramidecuadrangular_vertices, piramidecuadrangular_indices, 15, 18);
	meshList.push_back(piramide);
}

//Vértices de un cubo
void CrearCubo()
{
	unsigned int cubo_indices[] = {
		// front
		0, 1, 2,
		2, 3, 0,
		// right
		1, 5, 6,
		6, 2, 1,
		// back
		7, 6, 5,
		5, 4, 7,
		// left
		4, 0, 3,
		3, 7, 4,
		// bottom
		4, 5, 1,
		1, 0, 4,
		// top
		3, 2, 6,
		6, 7, 3
	};

GLfloat cubo_vertices[] = {
	// front
	-0.5f, -0.5f,  0.5f,
	0.5f, -0.5f,  0.5f,
	0.5f,  0.5f,  0.5f,
	-0.5f,  0.5f,  0.5f,
	// back
	-0.5f, -0.5f, -0.5f,
	0.5f, -0.5f, -0.5f,
	0.5f,  0.5f, -0.5f,
	-0.5f,  0.5f, -0.5f
};
Mesh *cubo = new Mesh();
cubo->CreateMesh(cubo_vertices, cubo_indices,24, 36);
meshList.push_back(cubo);
}

void CrearLetrasyFiguras()
{
	GLfloat vertices_letras[] = {	
			//X			Y			Z			R		G		B
			-1.0f,	-1.0f,		0.5f,			0.0f,	0.0f,	1.0f,
			1.0f,	-1.0f,		0.5f,			0.0f,	0.0f,	1.0f,
			1.0f,	1.0f,		0.5f,			0.0f,	0.0f,	1.0f,
			1.0f,	1.0f,		0.5f,			1.0f,	0.0f,	0.0f,
			-1.0f,  1.0f,		0.5f,			1.0f,	0.0f,	0.0f,
			-1.0f,	-1.0f,		0.5f,			1.0f,	0.0f,	0.0f,
			
	};
	MeshColor *letras = new MeshColor();
	letras->CreateMeshColor(vertices_letras,36);
	meshColorList.push_back(letras);

	GLfloat vertices_triangulomagenta[] = {
		//X			Y			Z			R		G		B
		-1.0f,	-1.0f,		0.5f,			1.0f,	0.0f,	1.0f,
		1.0f,	-1.0f,		0.5f,			1.0f,	0.0f,	1.0f,
		0.0f,	1.0f,		0.5f,			1.0f,	0.0f,	1.0f,
		
	};

	MeshColor* triangulomagenta = new MeshColor();
	triangulomagenta->CreateMeshColor(vertices_triangulomagenta, 18);
	meshColorList.push_back(triangulomagenta);

	GLfloat vertices_cuadradoazul[] = {
		//X			Y			Z			R		G		B
		-0.5f,	-0.5f,		0.5f,			0.0f,	0.0f,	1.0f,
		0.5f,	-0.5f,		0.5f,			0.0f,	0.0f,	1.0f,
		0.5f,	0.5f,		0.5f,			0.0f,	0.0f,	1.0f,
		-0.5f,	-0.5f,		0.5f,			0.0f,	0.0f,	1.0f,
		0.5f,	0.5f,		0.5f,			0.0f,	0.0f,	1.0f,
		-0.5f,	0.5f,		0.5f,			0.0f,	0.0f,	1.0f,

	};

	MeshColor* cuadradoazul = new MeshColor();
	cuadradoazul->CreateMeshColor(vertices_cuadradoazul, 36);
	meshColorList.push_back(cuadradoazul);


}


void CreateShaders()
{

	Shader *shader1 = new Shader(); //shader para usar índices: objetos: cubo y  pirámide
	shader1->CreateFromFiles(vShader, fShader);
	shaderList.push_back(*shader1);

	Shader *shader2 = new Shader();//shader para usar color como parte del VAO: letras 
	shader2->CreateFromFiles(vShaderColor, fShaderColor);
	shaderList.push_back(*shader2);
	//shaders nuevos 

	Shader* shaderRojo = new Shader();
	shaderRojo->CreateFromFiles(vShaderRojo, fShader);
	shaderList.push_back(*shaderRojo);

	Shader *shaderVerde = new Shader();
	shaderVerde->CreateFromFiles(vShaderVerde, fShader);
	shaderList.push_back(*shaderVerde);

	Shader *shaderAzul = new Shader();
	shaderAzul->CreateFromFiles(vShaderAzul, fShader);
	shaderList.push_back(*shaderAzul);

	Shader *shaderCafe = new Shader();
	shaderCafe->CreateFromFiles(vShaderCafe, fShader);
	shaderList.push_back(*shaderCafe);

	Shader *shaderMagenta = new Shader();
	shaderMagenta->CreateFromFiles(vShaderMagenta, fShader);
	shaderList.push_back(*shaderMagenta);

	Shader *shaderAmarillo = new Shader();
	shaderAmarillo->CreateFromFiles(vShaderAmarillo, fShader);
	shaderList.push_back(*shaderAmarillo);

	Shader* shaderNegro = new Shader();
	shaderNegro->CreateFromFiles(vShaderNegro, fShader);
	shaderList.push_back(*shaderNegro);
}


int main()
{
	mainWindow = Window(800, 600);
	mainWindow.Initialise();
	CreaPiramide(); //índice 0 en MeshList
	CrearCubo();//índice 1 en MeshList
	CrearPiramideCuadrangular(); //índice 2 en MeshList
	CrearLetrasyFiguras(); //usa MeshColor, índices en MeshColorList
	CreateShaders();
	GLuint uniformProjection = 0;
	GLuint uniformModel = 0;
	//Projection: Matriz de Dimensión 4x4 para indicar si vemos en 2D( orthogonal) o en 3D) perspectiva
	//glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f);
	glm::mat4 projection = glm::perspective(glm::radians(60.0f)	,mainWindow.getBufferWidth() / mainWindow.getBufferHeight(), 0.1f, 100.0f);
	
	//Model: Matriz de Dimensión 4x4 en la cual se almacena la multiplicación de las transformaciones geométricas.
	glm::mat4 model(1.0); //fuera del while se usa para inicializar la matriz con una identidad
	
	//a partir de aquí declaramos las figuras
	//FIGURA 1 
	//POSTE IZQUIERDO
	glm::mat4 modelTorreIzq1(1.0f);
	modelTorreIzq1 = glm::translate(modelTorreIzq1, glm::vec3(-4.3f, 1.5f, -7.0f));
	glm::mat4 modelTorreIzq2(1.0f);
	modelTorreIzq2 = glm::translate(modelTorreIzq2, glm::vec3(-4.3f, 0.5f, -7.0f));
	glm::mat4 modelTorreIzq3(1.0f);
	modelTorreIzq3 = glm::translate(modelTorreIzq3, glm::vec3(-4.3f, -0.5f, -7.0f));
	glm::mat4 modelTorreIzq4(1.0f);
	modelTorreIzq4 = glm::translate(modelTorreIzq4, glm::vec3(-4.3f, -1.5f, -7.0f));

	//POSTE DERECHO
	glm::mat4 modelTorreDer1(1.0f);
	modelTorreDer1 = glm::translate(modelTorreDer1, glm::vec3(-2.3f, 1.5f, -7.0f));
	glm::mat4 modelTorreDer2(1.0f);
	modelTorreDer2 = glm::translate(modelTorreDer2, glm::vec3(-2.3f, 0.5f, -7.0f));
	glm::mat4 modelTorreDer3(1.0f);
	modelTorreDer3 = glm::translate(modelTorreDer3, glm::vec3(-2.3f, -0.5f, -7.0f));
	glm::mat4 modelTorreDer4(1.0f);
	modelTorreDer4 = glm::translate(modelTorreDer4, glm::vec3(-2.3f, -1.5f, -7.0f));

	//PIRAMIDE AMARILLA
	glm::mat4 modelTrianguloAmarillo(1.0f);
	modelTrianguloAmarillo = glm::translate(modelTrianguloAmarillo, glm::vec3(-3.3f, 1.0f, -7.0f));
	modelTrianguloAmarillo = glm::rotate(modelTrianguloAmarillo, 180.0f * toRadians,glm::vec3(0.0f, 0.0f, 1.0f));

	//Pirámide roja
	glm::mat4 modelTrianguloRojo(1.0f);
	modelTrianguloRojo = glm::translate(modelTrianguloRojo, glm::vec3(-3.3f, 0.0f, -7.0f));
	modelTrianguloRojo = glm::rotate(modelTrianguloRojo, 180.0f * toRadians,glm::vec3(0.0f, 0.0f, 1.0f));
	
	//PIRAMIDE verde
	glm::mat4 modelTrianguloVerde(1.0f);
	modelTrianguloVerde = glm::translate(modelTrianguloVerde, glm::vec3(-3.3f, -1.0f, -7.0f));
	modelTrianguloVerde = glm::rotate(modelTrianguloVerde, 180.0f * toRadians,glm::vec3(0.0f, 0.0f, 1.0f));

	//FIGURA 2
	//PIRAMIDE AMARILLA
	glm::mat4 modelCuadradoAmarillo(1.0f);
	modelCuadradoAmarillo = glm::translate(modelCuadradoAmarillo, glm::vec3(-0.5f, 0.5f, -7.0f));

	//PIRAMIDE ROJA
	glm::mat4 modelCuadradoRojo(1.0f);
	modelCuadradoRojo = glm::translate(modelCuadradoRojo, glm::vec3(0.5f, 0.5f, -7.0f));

	//PIRAMIDE MAGENTA
	glm::mat4 modelCuadradoMagenta(1.0f);
	modelCuadradoMagenta = glm::translate(modelCuadradoMagenta, glm::vec3(-0.5f, -0.5f, -7.0f));

	//PIRAMIDE VERDE
	glm::mat4 modelCuadradoVerde(1.0f);
	modelCuadradoVerde = glm::translate(modelCuadradoVerde, glm::vec3(0.5f, -0.5f, -7.0f));

	//PIRAMIDE AZUL
	glm::mat4 modelCuadradoAzul(1.0f);
	modelCuadradoAzul = glm::translate(modelCuadradoAzul, glm::vec3(0.0f, 0.0f, -7.0f));
	modelCuadradoAzul = glm::rotate(modelCuadradoAzul, 90.0f * toRadians, glm::vec3(1.0f, 0.0f, 0.0f));
	modelCuadradoAzul = glm::rotate(modelCuadradoAzul, 45.0f * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));

	//PIRAMIDE CAFE
	glm::mat4 modelCuadradoCafe(1.0f);
	modelCuadradoCafe = glm::translate(modelCuadradoCafe, glm::vec3(0.0f, 0.0f, -6.7f));
	modelCuadradoCafe = glm::rotate(modelCuadradoCafe, 90.0f * toRadians, glm::vec3(1.0f, 0.0f, 0.0f));
	modelCuadradoCafe = glm::rotate(modelCuadradoCafe, 45.0f * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));
	modelCuadradoCafe = glm::scale(modelCuadradoCafe, glm::vec3(0.4f, 0.4f, 0.4f));



	//FIGURA 3 TRIFUERZA
	//PIRAMIDE MAGENTA
	glm::mat4 modelTrifuerzaMagenta(1.0f);
	modelTrifuerzaMagenta = glm::translate(modelTrifuerzaMagenta, glm::vec3(3.2f, 0.70f, -7.0f));

	//PIRAMIDE VERDE
	glm::mat4 modelTrifuerzaVerde(1.0f);
	modelTrifuerzaVerde = glm::translate(modelTrifuerzaVerde, glm::vec3(2.7f, -0.45f, -7.0f));

	//PIRAMIDE ROJA
	glm::mat4 modelTrifuerzaRoja(1.0f);
	modelTrifuerzaRoja = glm::translate(modelTrifuerzaRoja, glm::vec3(3.7f, -0.45f, -7.0f));

	//PIRAMIDE AMARILLA
	glm::mat4 modelTrifuerzaAmarilla(1.0f);
	modelTrifuerzaAmarilla = glm::translate(modelTrifuerzaAmarilla, glm::vec3(3.2f, -0.15f, -6.9f));
	modelTrifuerzaAmarilla = glm::rotate(modelTrifuerzaAmarilla, 180.0f * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));

	//BARRA NEGRA
	//CUBO NEGRO
	glm::mat4 modelBarraNegra1(1.0f);
	modelBarraNegra1 = glm::translate(modelBarraNegra1, glm::vec3(-4.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra2(1.0f);
	modelBarraNegra2 = glm::translate(modelBarraNegra2, glm::vec3(-3.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra3(1.0f);
	modelBarraNegra3 = glm::translate(modelBarraNegra3, glm::vec3(-2.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra4(1.0f);
	modelBarraNegra4 = glm::translate(modelBarraNegra4, glm::vec3(-1.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra5(1.0f);
	modelBarraNegra5 = glm::translate(modelBarraNegra5, glm::vec3(0.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra6(1.0f);
	modelBarraNegra6 = glm::translate(modelBarraNegra6, glm::vec3(1.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra7(1.0f);
	modelBarraNegra7 = glm::translate(modelBarraNegra7, glm::vec3(2.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra8(1.0f);
	modelBarraNegra8 = glm::translate(modelBarraNegra8, glm::vec3(3.0f, -2.3f, -7.0f));

	//CUBO NEGRO
	glm::mat4 modelBarraNegra9(1.0f);
	modelBarraNegra9 = glm::translate(modelBarraNegra9, glm::vec3(4.0f, -2.3f, -7.0f));


	//Loop mientras no se cierra la ventana
	while (!mainWindow.getShouldClose())
	{
		//Recibir eventos del usuario
		glfwPollEvents();
		//Limpiar la ventana
		glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Se agrega limpiar el buffer de profundidad


		/*
		//Para el cubo y las pirámides se usa el primer set de shaders con índice 0 en ShaderList
		shaderList[0].useShader();
		uniformModel = shaderList[0].getModelLocation();
		uniformProjection = shaderList[0].getProjectLocation();
		angulo += 0.01;
		//Inicializar matriz de dimensión 4x4 que servirá como matriz de modelo para almacenar las transformaciones geométricas
		model = glm::mat4(1.0);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -3.0f));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));//FALSE ES PARA QUE NO SEA TRANSPUESTA
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[1]->RenderMesh();


		//Para las letras hay que usar el segundo set de shaders con índice 1 en ShaderList
		shaderList[1].useShader();
		uniformModel = shaderList[1].getModelLocation();
		uniformProjection = shaderList[1].getProjectLocation();

		//Inicializar matriz de dimensión 4x4 que servirá como matriz de modelo para almacenar las transformaciones geométricas
		model = glm::mat4(1.0);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -4.0f));
		//
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));//FALSE ES PARA QUE NO SEA TRANSPUESTA y se envían al shader como variables de tipo uniform
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshColorList[0]->RenderMeshColor();*/
		//========================================================
		//A PARTIR DE AQUI GENERACIÓN DE FIGURAS 
		//POSTE IZQUIERDO Y DERECHO
		shaderList[5].useShader();
		uniformModel = shaderList[5].getModelLocation();
		uniformProjection = shaderList[5].getProjectLocation();
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));

		//Poste izquierdo
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreIzq1));
		meshList[1]->RenderMesh();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreIzq2));
		meshList[1]->RenderMesh();

		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreIzq3));
		meshList[1]->RenderMesh();

		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreIzq4));
		meshList[1]->RenderMesh();

		/*BREVE RECORDATORIO
		*MESHLIST
		*PIRAMIDE TRIANGULAR	ID 0
		*CUBO					ID 1
		*PIRAMIDE CUADRANGULAR	ID 2
		*/
		//Poste derecho
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreDer1));
		meshList[1]->RenderMesh();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreDer2));
		meshList[1]->RenderMesh();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreDer3));
		meshList[1]->RenderMesh();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTorreDer4));
		meshList[1]->RenderMesh();
		//priamide amarilla
		shaderList[7].useShader();
		uniformModel = shaderList[7].getModelLocation();
		uniformProjection = shaderList[7].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrianguloAmarillo));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[0]->RenderMesh();
		//priamide roja
		shaderList[2].useShader();
		uniformModel = shaderList[2].getModelLocation();
		uniformProjection = shaderList[2].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrianguloRojo));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[0]->RenderMesh();
		//priamide verde
		shaderList[3].useShader();
		uniformModel = shaderList[3].getModelLocation();
		uniformProjection = shaderList[3].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrianguloVerde));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[0]->RenderMesh();
		//FIGURA 2
		//PIRAMIDE AMARILLA
		shaderList[7].useShader();
		uniformModel = shaderList[7].getModelLocation();
		uniformProjection = shaderList[7].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoAmarillo));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE ROJA
		shaderList[2].useShader();
		uniformModel = shaderList[2].getModelLocation();
		uniformProjection = shaderList[2].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoRojo));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE MAGENTA
		shaderList[6].useShader();
		uniformModel = shaderList[6].getModelLocation();
		uniformProjection = shaderList[6].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoMagenta));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE VERDE
		shaderList[3].useShader();
		uniformModel = shaderList[3].getModelLocation();
		uniformProjection = shaderList[3].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoVerde));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE AZUL
		shaderList[4].useShader();
		uniformModel = shaderList[4].getModelLocation();
		uniformProjection = shaderList[4].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoAzul));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE CAFE
		shaderList[5].useShader();
		uniformModel = shaderList[5].getModelLocation();
		uniformProjection = shaderList[5].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelCuadradoCafe));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//FIGURA 3 TRIFUERZA
		//PIRAMIDE MAGENTA
		shaderList[6].useShader();
		uniformModel = shaderList[6].getModelLocation();
		uniformProjection = shaderList[6].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrifuerzaMagenta));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE VERDE
		shaderList[3].useShader();
		uniformModel = shaderList[3].getModelLocation();
		uniformProjection = shaderList[3].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrifuerzaVerde));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE ROJA
		shaderList[2].useShader();
		uniformModel = shaderList[2].getModelLocation();
		uniformProjection = shaderList[2].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrifuerzaRoja));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//PIRAMIDE AMARILLA
		shaderList[7].useShader();
		uniformModel = shaderList[7].getModelLocation();
		uniformProjection = shaderList[7].getProjectLocation();
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelTrifuerzaAmarilla));
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		meshList[2]->RenderMesh();

		//BARRA NEGRA
				//BARRA NEGRA
		shaderList[8].useShader();
		uniformModel = shaderList[8].getModelLocation();
		uniformProjection = shaderList[8].getProjectLocation();
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra1));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra2));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra3));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra4));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra5));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra6));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra7));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra8));
		meshList[1]->RenderMesh();

		//CUBO NEGRO
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelBarraNegra9));
		meshList[1]->RenderMesh();

		//=======
		glUseProgram(0);
		mainWindow.swapBuffers();

	}
	return 0;
}
// inicializar matriz: glm::mat4 model(1.0);
// reestablecer matriz: model = glm::mat4(1.0);
//Traslación
//model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
//////////////// ROTACIÓN //////////////////
//model = glm::rotate(model, 45 * toRadians, glm::vec3(0.0f, 1.0f, 0.0f));
////////////////  ESCALA ////////////////
//model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.5f));
///////////////////// T+R////////////////
/*model = glm::translate(model, glm::vec3(valor, 0.0f, 0.0f));
model = glm::rotate(model, 45 * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));
model = glm::rotate(model, glm::radians(angulo), glm::vec3(0.0f, 1.0f, 0.0f));
*/
/////////////R+T//////////
/*model = glm::rotate(model, 45 * toRadians, glm::vec3(0.0f, 0.0f, 1.0f));
model = glm::translate(model, glm::vec3(valor, 0.0f, 0.0f));
*/