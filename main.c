/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "ai_datatypes_defines.h"
#include "ai_platform.h"
#include "model.h"
#include "model_data.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define INPUT_WIDTH 32
#define INPUT_HEIGHT 32
#define OUTPUT_SIZE 6
#define ACTIVATIONS_SIZE 85248
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
float in_data[32][32] = {
			{-16.158604,  -12.415177,  -12.210333,  -18.36251,   -15.69414,   -17.554686,
			  -18.125128,  -21.209883,  -17.78651,    -7.9683886,  -2.492594,  -17.23075,
			  -19.069122,  -12.512004,  -15.877872,  -15.984207,  -26.954317,  -13.208853,
			  -25.937496,  -31.602365,  -14.668198,  -13.012035,  -22.3986,   -19.78596,
			  -18.970612,  -20.240158,  -15.066954,  -20.863754,  -18.268364,   -5.668753,
			  -16.389273,  -23.378042 },
			 {-25.838755,  -18.0638,    -19.33529,   -18.427141,  -16.854542,  -25.174063,
			  -18.551664,  -18.016096,  -23.247309,  -19.661186,  -21.386324,  -16.954042,
			  -23.32107,  -24.880175,  -24.994986,  -28.809898,  -25.774202,  -33.509502,
			  -29.781061,  -35.538795,  -36.688564,  -41.71554,   -45.43093,   -45.268387,
			  -42.461666,  -41.30339,   -39.339165,  -40.62976,   -38.0232,    -25.929087,
			  -39.70083,   -42.83731  },
			 {-27.988646,  -22.08993,   -20.947329,  -18.733559,  -24.835268,  -23.383694,
			  -15.825087,  -14.9850445, -20.163277,  -31.506807,  -23.87562,   -26.575928,
			  -25.029312,  -25.135105,  -23.370445,  -27.303257,  -24.354181,  -31.076706,
			  -30.588331,  -37.46262,   -44.082417,  -51.006912,  -48.707806,  -49.726112,
			  -48.734646,  -52.015804,  -46.92951,   -46.801445,  -47.291084, -48.81962,
			  -50.098488,  -52.001328 },
			 {-25.702314,  -22.202284,  -27.80337 ,  -22.486319,  -17.623625,  -24.50802,
			  -18.352602,  -22.751085,  -18.592716 , -28.209597,  -27.175034,  -21.928942,
			  -25.810423,  -25.480558,  -29.215918 , -27.587833,  -25.59847,   -26.187185,
			  -33.899017, -39.14272,   -49.77855 ,  -55.305843,  -52.034943,  -54.88966,
			  -52.36133,   -47.928905,  -46.985584,  -50.05307,   -50.716187,  -49.23975,
			  -58.63798,   -57.70115  },
			 {-22.800365,  -22.033361,  -25.309385,  -30.530203,  -21.941408,  -20.672453,
			  -20.885958,  -18.267124,  -21.806198,  -20.30055,   -21.821203,  -20.29396,
			  -26.935863,  -29.215452,  -26.008287,  -29.068857,  -26.409481,  -26.561325,
			  -35.10151 ,  -40.689922,  -51.11313,   -55.269047,  -53.303734,  -58.51334,
			  -58.145214,  -49.717808,  -48.970013,  -59.316692,  -55.161545,  -49.87745,
			  -61.880154  -54.75874  },
			 {-24.318665,  -20.94098 ,  -24.093292 , -20.349167,  -20.614103,  -21.614063,
			  -22.729015,  -19.774603,  -24.209032 , -18.44095,   -27.548798,  -25.296686,
			  -19.962435,  -22.252028,  -22.977877 , -24.43083,   -26.114916,  -28.265902,
			  -35.16078,   -43.943935,  -53.91789 ,  -56.82905,   -49.6434,    -57.798824,
			  -58.28516,   -50.08774,   -56.241016 , -55.900887,  -55.856842,  -58.99387,
			  -56.872715,  -54.120796 },
			 {-22.358576,  -15.202675,  -21.369555,  -15.872864,  -18.61111,   -21.229742,
			  -20.986547,  -19.500156,  -24.524162,  -18.83486,   -29.472387,  -20.338644,
			  -25.137156,  -22.140833,  -19.797533,  -25.594997,  -27.845297,  -33.23755,
			  -35.8736 ,   -38.055126,  -47.127403,  -51.529755,  -51.611603,  -54.97339,
			  -55.715794,  -53.36163,   -52.631878,  -53.192345,  -58.004646,  -61.626564,
			  -59.55562,   -57.22662  },
			 {-23.410177,  -17.451534,  -22.977892,  -19.269276,  -18.463333,  -16.021273,
			  -21.889694,  -19.270561,  -22.026587,  -18.784775,  -25.873793,  -17.534655,
			  -28.253107,  -26.235855,  -27.302206,  -26.078106,  -23.444723,  -27.975231,
			  -30.785023,  -36.59905,   -46.57741,   -55.31683 ,  -54.704613,  -57.22143,
			  -57.61696 ,  -53.274876,  -55.582626,  -55.30449,   -54.205574,  -62.767357,
			  -62.98202 ,  -61.55223  },
			 {-30.036875,  -22.137981,  -25.145819,  -21.124735,  -18.590813,  -21.732273,
			  -20.266148,  -21.906767,  -18.821669,  -23.576641,  -24.131887,  -17.877628,
			  -23.409266,  -20.264513,  -24.168322,  -23.808447,  -27.893627,  -25.52124,
			  -34.619873,  -37.48016,   -55.68251,   -60.007343,  -54.727737,  -58.15666,
			  -58.850395,  -58.18443 ,  -54.373497,  -57.583626,  -58.21446 ,  -62.200768,
			  -57.63641,   -58.286594 },
			 {-34.570015,  -23.158817,  -25.53192,   -20.285025,  -16.359097,  -18.56668,
			  -17.307243,  -21.831837,  -18.525637,  -21.346857,  -25.551422,  -16.110704,
			  -22.07923,   -19.570936,  -22.495996,  -25.883669,  -23.418379,  -23.345955,
			  -38.102577,  -35.822834,  -54.390076,  -58.47357,   -49.810776,  -62.64569,
			  -58.08886,   -59.154396,  -59.8933,    -58.790855,  -57.916283,  -59.723846,
			  -53.439327,  -57.234325 },
			 {-32.381447,  -22.234179,  -14.862073,  -19.77223,   -15.721699,  -19.755373,
			  -16.934435,  -15.317165,  -18.451784,  -18.463106,  -19.918074,  -16.843693,
			  -20.284122,  -18.571878,  -22.92668,   -21.346466,  -22.247755,  -27.077356,
			  -35.96868,   -39.232502,  -51.300777,  -56.17556,   -52.4923,    -63.86187,
			  -59.00433,   -56.687008,  -56.508232,  -55.057087,  -58.417397, -57.927048,
			  -63.00624,   -57.51603  },
			 {-27.612913,  -18.92101,   -12.923177,  -17.914936,  -16.852516,  -22.40702,
			  -17.225702,  -16.376286, -13.943138,  -20.656076,  -21.583176,  -17.471636,
			  -20.834257,  -19.035496,  -25.737541,  -20.080717,  -22.631735,  -22.379673,
			  -30.283148,  -34.064274,  -55.73477,   -53.78707,   -56.61758,   -63.984947,
			  -61.581272,  -57.389946,  -53.876076,  -55.69377,   -61.61789,   -55.581978,
			  -66.06614,   -54.515415 },
			 {-26.486647,  -22.53181,   -21.44352,   -17.122929,  -24.235296,  -18.344585,
			  -21.656189,  -18.05441,   -17.40509,   -18.034481,  -24.14151,   -19.415943,
			  -23.079762, -22.47566,   -26.370298,  -24.470158,  -23.497486,  -24.47188,
			  -30.772205,  -38.94191,   -60.691925, -56.2088,    -58.711136,  -63.819283,
			  -61.435417,  -55.863228,  -56.362144,  -55.40782,   -62.0362,    -60.415726,
			  -64.307045,  -50.89155  },
			 {-29.410236,  -25.387007,  -23.28724,   -21.602404,  -22.166487,  -19.27613,
			  -19.53806,   -25.713726,  -27.733484,  -27.542204,  -25.983938,  -26.170977,
			  -29.284105,  -25.932943,  -24.630957,  -31.770506,  -30.566883,  -30.416515,
			  -35.306927,  -48.899456,  -59.819786,  -58.06984,   -57.24468,   -62.75408,
			  -65.811226,  -57.31887,   -59.18421,   -58.256462,  -60.44624,   -64.97555,
			  -62.16165,   -52.727795 },
			 {-31.596182,  -32.293873,  -31.284111,  -25.277971,  -28.158405,  -26.084707,
			  -24.434822,  -27.005095,  -25.865074,  -26.60275,   -29.86652,   -28.29878,
			  -32.462822,  -29.921648,  -26.324898,  -33.29479,   -35.168488,  -37.299046,
			  -39.06666,   -45.87351,   -59.59877,   -58.113335,  -59.160927,  -64.71268,
			  -63.265247,  -56.803444,  -54.496063,  -57.12923,   -63.877953,  -62.078407,
			  -59.86813,   -54.693275 },
			 {-36.38828,   -37.876007,  -36.81171,   -32.701645,  -29.796957,  -32.999935,
			  -31.363047,  -26.864592,  -27.660421,  -31.967318,  -32.738216,  -35.664185,
			  -37.067436,  -36.288853,  -37.419758,  -36.324127,  -36.78409,   -41.73009,
			  -43.90117,   -53.42164,   -63.769398,  -61.274902,  -67.9968,    -64.718216,
			  -60.99899,   -61.091957,  -54.8065,    -58.908005,  -62.691883,  -67.19626,
			  -64.25208,   -63.32438  },
			 {-35.838886,  -39.648293,  -36.55884,   -34.267548,  -33.175953,  -33.51721,
			  -31.286814,  -35.378307,  -37.26909,   -38.42866,   -38.636612,  -38.54284,
			  -41.129757,  -43.17068,   -40.72587,   -40.149094,  -42.719707,  -51.56925,
			  -52.549835,  -62.94363,   -65.44097,  -60.935825,  -63.654587,  -63.96956,
			  -64.03819,   -63.191284, -64.36905,   -62.8705,    -65.21993,   -63.105183,
			  -66.173096,  -61.77088  },
			 {-40.208103,  -39.75894,   -37.369083,  -41.249825,  -35.44952,   -38.019634,
			  -38.679424,  -40.855938,  -38.06752,   -37.669136,  -42.335075,  -42.670853,
			  -42.884487,  -47.268597,  -43.647152,  -46.619495,  -50.653225,  -53.173897,
			  -59.343,     -65.85985,   -66.90207,   -64.967094,  -66.321556,  -66.88017,
			  -67.56491,   -67.36714,   -69.55868,   -64.3729,    -68.865166,  -65.58912,
			  -66.61667,   -67.42127  },
			 {-45.696457,  -46.274994,  -39.65305,   -43.042824,  -39.2895,    -43.765747,
			  -41.643826,  -40.355194,  -40.645367,  -40.09999,   -39.130676,  -44.333855,
			  -43.00985,   -47.46173,   -48.60266,   -52.92379,   -54.76942,   -56.17881,
			  -63.77068,   -65.17624,   -68.12206,   -66.665184,  -66.62401,   -67.27908,
			  -66.0663,    -70.67787,   -68.37234,   -66.369606,  -67.50075,   -65.62515,
			  -67.72594,   -66.2072   },
			 {-50.524994,  -47.51725,   -47.157013,  -49.066628,  -46.783333,  -47.635506,
			  -49.067272,  -44.934647,  -46.100136,  -46.78018,   -48.628883,  -54.559406,
			  -53.67239,   -54.08967,   -53.9843,    -58.387306,  -57.447006,  -61.19591,
			  -67.75886,   -67.55819,   -68.34216,   -68.05937,  -67.02773,   -67.1794,
			  -66.93189,   -69.17167,   -67.91384,  -66.979645,  -68.356964,  -66.01499,
			  -67.660576,  -67.26355  },
			 {-54.977943,  -53.72458,   -52.73626,   -55.06867,   -51.692734, -51.07182,
			  -49.153175,  -52.122272,  -53.686653,  -53.651886,  -56.549255, -55.248375,
			  -58.63564,   -62.04163,   -57.502518,  -63.404716,  -63.82641,  -69.20075,
			  -70.16499,   -69.94325,   -69.384445,  -68.36814,   -69.16291,   -71.546715,
			  -68.35975,   -71.59096,  -68.34741,   -66.61211,   -71.80472,   -69.805664,
			  -69.5424,    -68.22644  },
			 {-56.421402,  -55.391487,  -53.690422,  -56.921394,  -51.738655,  -51.46924,
			  -53.950134,  -54.242,     -53.25617,   -54.681263,  -55.39625,   -58.080956,
			  -58.871212,  -61.735645,  -62.017982,  -62.002953,  -67.17794,   -65.66183,
			  -70.4316,    -69.68465,   -69.38041,   -68.751915,  -66.98998,   -71.22623,
			  -68.983345,  -69.887024,  -67.91534,   -67.10588,   -69.44976,   -70.724174,
			  -70.80484,   -70.53814  },
			 {-59.789833,  -54.689487,  -57.09885,   -55.00086,   -56.196476,  -54.013096,
			  -55.877754,  -58.052902,  -55.83404,   -53.75094,   -57.483025,  -57.244984,
			  -57.323395,  -63.21938,   -62.346424,  -64.55816,   -66.83957,   -69.4881,
			  -71.23152,   -70.26738,   -68.46624,   -69.86781,   -69.571266,  -73.70306,
			  -71.12289,   -69.71234,   -71.05424,   -68.538124,  -69.91524,   -69.46141,
			  -71.24913,   -72.07711  },
			 {-63.04359,   -60.25226,   -62.606728,  -60.289047,  -59.286324,  -57.319473,
			  -62.105583,  -60.498863,  -56.721043,  -59.467712,  -61.649536,  -60.25418,
			  -65.00476,   -66.15066,   -65.72187,   -66.31857,   -67.27256,   -69.38085,
			  -70.870346,  -70.2639,    -67.68846,   -69.65687,   -68.05722,   -70.17875,
			  -69.583885,  -68.58741,   -70.924286,  -67.53082,   -71.79875,   -68.60032,
			  -71.056496,  -67.776405 },
			 {-67.65329,   -62.066353,  -63.806896,  -65.57147,   -61.706028,  -62.264374,
			  -62.271477,  -62.65731,   -62.979103,  -62.9392,    -63.592445,  -64.563324,
			  -64.93214,   -67.69329,   -67.04021,   -69.266,     -68.76641,   -69.7599,
			  -69.36843,   -69.288925,  -68.36036,   -69.08196,   -67.50771,   -68.142944,
			  -69.31695,   -68.7067,    -70.391396,  -68.81961,   -70.23241,   -68.66618,
			  -70.62414,   -67.86364  },
			 {-68.292244,  -67.5948,    -63.76941,   -66.27073,   -64.36053,   -65.323616,
			  -63.962944,  -62.634274,  -65.704575,  -64.19899,   -69.16658,   -66.424484,
			  -69.27298,   -68.14006,   -69.59405,   -67.967766,  -69.23531,   -67.40442,
			  -68.76721,   -66.66983,   -67.27909,   -66.693726,  -66.783745,  -67.558945,
			  -68.62926,   -68.26242,   -69.91525,   -69.14482,   -68.763245,  -69.64245,
			  -69.28392,   -67.56104  },
			 {-66.69399,   -65.27654,   -64.30782,   -64.12019,   -61.985092,  -65.51747,
			  -64.65753,   -64.10087,   -65.83421,   -64.278915,  -66.9739,    -64.544235,
			  -66.95412,   -65.66749,   -66.26738,   -64.78058,   -62.748222,  -62.776833,
			  -65.29543,   -63.67329,   -64.843925,  -65.479485,  -65.79004,   -66.11205,
			  -64.58579,   -64.71843,   -67.09574,   -65.96661,   -64.91661,   -64.836685,
			  -63.988106,  -64.274414 },
			 {-68.448685,  -65.479095,  -66.28872,   -66.957924,  -67.013054,  -67.697044,
			  -67.28479,   -66.15369,   -66.04991,   -66.22503,   -65.74024,   -65.69993,
			  -65.93397,   -66.84542,   -64.56844,   -66.792755,  -65.20207,   -65.74169,
			  -68.552444,  -65.580475,  -66.59949,   -67.31246,   -65.81103,   -67.61989,
			  -64.43597,   -66.539085,  -66.60732,   -65.3966,    -67.474335,  -65.85902,
			  -66.37593,   -67.40507  },
			 {-72.21968,   -69.016815,  -69.31275,   -68.20368,   -67.17164,   -69.793564,
			  -70.34142,   -67.59937,   -70.54207,   -67.39806,   -68.16861,   -70.1114,
			  -67.91846,   -69.56987,   -66.81267,   -68.98803,   -67.23667,   -71.20693,
			  -71.9551,    -69.56181,   -68.82613,   -68.53738,   -69.48773,   -69.43195,
			  -68.46054,   -67.943924,  -68.58371,   -67.43621,   -67.42534,   -68.47603,
			  -68.18489,   -68.90794  },
			 {-68.859184,  -66.059135,  -66.60655,   -65.795746,  -66.41252,   -67.93663,
			  -65.51294,   -67.26168,   -68.03732,   -64.67897,   -66.38271,   -64.80129,
			  -65.69213,   -68.28692,   -63.865223,  -68.18584,   -66.30863,   -67.937706,
			  -68.09958,   -66.88539,   -66.25816,   -66.979225,  -65.08717,   -67.70032,
			  -65.08479,   -65.90495,   -64.02124,   -64.30076,   -66.808464,  -64.102554,
			  -67.47176,   -65.77069,  },
			 {-65.60114,   -63.56896,   -63.279655,  -65.126434,  -61.576424,  -65.19994,
			  -63.79445,   -63.149826,  -64.24617,   -62.17792,   -65.25298,   -62.80787,
			  -64.59685,   -64.28312,   -64.6348,    -66.29525,   -62.401825,  -63.35576,
			  -64.66783,   -63.776665,  -64.94376,   -62.724464,  -63.30819,   -64.15745,
			  -63.155064,  -64.516365,  -62.8594,    -64.68,      -64.83412,   -63.92519,
			  -64.96524,   -62.631763 },
			 {-64.35018,   -62.076073,  -63.565258,  -64.40493,   -60.663498,  -63.40305,
			  -63.663498,  -59.889294,	 -63.163113,  -64.29334,  -63.069366,  -63.296772,
			  -65.36505,   -63.45748,   -64.32508,   -64.3523,    -61.065693,  -64.218666,
			  -64.23693,   -63.22297,   -66.601814,  -60.356506,  -63.173233,  -63.506317,
			  -61.61365,   -63.29631,   -61.454437,  -64.893814,  -63.86886,   -63.346897,
			  -63.15289,   -63.64736  }};
ai_u8 activations[ACTIVATIONS_SIZE] = {0};


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
CRC_HandleTypeDef hcrc;

UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CRC_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

	char buf[100];
	int buf_len =0;
	ai_error ai_err;

	ai_handle model = AI_HANDLE_NULL;

	AI_ALIGNED(4) ai_i8 in_data[AI_MODEL_IN_1_SIZE_BYTES];
	AI_ALIGNED(4) ai_i8 out_data[AI_MODEL_OUT_1_SIZE_BYTES];

	ai_buffer ai_input[AI_MODEL_IN_NUM] = AI_MODEL_IN;
	ai_buffer ai_output[AI_MODEL_OUT_NUM] = AI_MODEL_OUT;

	ai_input[0].data = AI_HANDLE_PTR(in_data);
	ai_output[0].data = AI_HANDLE_PTR(out_data);

	/* Set pointers to the actual data buffers */
	ai_input[0].data = AI_HANDLE_PTR(in_data);
	ai_input[0].shape.data = (ai_shape_dimension[]){1, INPUT_HEIGHT, INPUT_WIDTH, 1};
	ai_input[0].shape.size = 4;

	ai_output[0].data = AI_HANDLE_PTR(out_data);
	ai_output[0].shape.data = (ai_shape_dimension[]){1, OUTPUT_SIZE};
	ai_output[0].shape.size = 2;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  ai_network_params ai_params = {
       AI_MODEL_DATA_WEIGHTS(g_model_weights_table[1]),
       AI_MODEL_DATA_ACTIVATIONS(activations)
     };
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_CRC_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
//  buf_len = sprintf(buf, "STM32 X-Cube-AI test\r\nBronchiectasis = 0, Bronchialitis = 1, COPD = 2, Healthy = 3, Pneumonia = 4, URTI = 5\r\n");
//  HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);

   // Create instance of neural network
   ai_err = ai_model_create(&model, AI_MODEL_DATA_CONFIG);
   if (ai_err.type != AI_ERROR_NONE)
   {
     buf_len = sprintf(buf, "Error: could not create NN instance\r\n");
     HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);
     while(1);
   }

   // Initialize neural network
   if (!ai_model_init(model, &ai_params))
   {
     buf_len = sprintf(buf, "Error: could not initialize NN\r\n");
     HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);
     while(1);
   }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  buf_len = sprintf(buf, "STM32 X-Cube-AI test\r\nBronchiectasis = 0, Bronchialitis = 1, COPD = 2, Healthy = 3, Pneumonia = 4, URTI = 5\r\n");
	   HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);
	  // Perform inference
	   ai_i32 nbatch = ai_model_run(model, ai_input, ai_output);
		if (nbatch == 1) {
		  buf_len = sprintf(buf, "Error: could not run inference\r\n");
		  HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);
		}
	float y_val;
	uint32_t label;
	uint32_t k;
	// Find the max prediction score value from out_data and returning its index as label. (5 is for URTI).

	float max_val = ((float *)out_data)[0];
	for (uint32_t i = 1; i < AI_MODEL_OUT_1_SIZE; i++) {
	  float current_val = ((float *)out_data)[i];
	  if (current_val > max_val) {
		  max_val = current_val;
		  k = i;
	  }
	}
	y_val = max_val;
	label = k;
	buf_len = sprintf(buf,"Score: %f | Label: %d \r\n",y_val,label);
	HAL_UART_Transmit(&huart3, (uint8_t *)buf, buf_len, 100);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	HAL_Delay(5000);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);

  /*Configure GPIO pin : PB6 */
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */