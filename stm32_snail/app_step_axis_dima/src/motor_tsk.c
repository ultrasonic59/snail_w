#include <string.h>
#include <stdio.h>


#include "board.h"
#include "printk.h"

#include "snail_can_cmds.h"
#include "can.h"
#include "can_cmds.h"
#include "emul_eeprom.h"
#include "hdlc.h"

extern volatile uint8_t can_go_step_done;
extern uint8_t cur_state;
extern UINT mot_go_try_chain_isr(void);

volatile uint32_t num_Step = 0U;
static void stop_mot_step_tim(void);

uint8_t cur_mot_rej=DEF_MOT_REJ;
static uint8_t cur_mot_dir=0;
int32_t next_coord=0;

cmd_t cur_cmd={0};
void mot_spi_wr(uint8_t addr,uint16_t idata);
uint16_t mot_spi_rd(uint8_t addr);
void mot_spi_init(void);

void motor_task( void *pvParameters )
{
///  int ii=0;
 /// uint16_t t_len=0;
uint8_t btst=0;
uint8_t psk=0;
///uint16_t tst;
char key=0;
int nstep=300;
uint8_t dir=0;
uint8_t mot_rej=0;
printk("\n\r motor_task");
motor_init();

#if 0
set_sleep_mot(1);
////set_ena_mot(1);
set_reset_mot(1);
uDelay(1000);
set_reset_mot(0);
uDelay(20000);
init_step_mot();
////set_ena_mot(0);
///tst=mot_spi_rd(0x0);
///tst|=0x1;
///mot_spi_wr(0x0,tst);
 ena_mot(0) ;
#endif

for(;;)
{
/*
  if( g_hdlc.len_obr_dat){
    t_len=g_hdlc.len_obr_dat;
    g_hdlc.len_obr_dat=0;
        printk("\n\r len[%x]",t_len);

    for(ii=0;ii<t_len;ii++){
         printk("%x=[%x] ",ii,g_hdlc.obr_buff[ii]   );

    }

  }
*/
if(check_push_key_dbg())
  {
  key=get_byte_dbg() ;
  switch(key)
    {
    case 'a':
      nstep += 100;
      break;
    case 's':
      if(nstep)
        nstep-= 100;
        break;
    case 'd':
      dir ++;
      dir&=0x1;
      break;
    case 'm':
      mot_rej=get_mot_rej();
      mot_rej ++;
      if(mot_rej>8)
        mot_rej=0;
      set_mot_rej(mot_rej);
////     mot_rej&=0x7;
      break;
    case 'p':
      ena_check_conc=0;
     psk=1;
      break;
    case 'P':
          ena_check_conc=1;

     psk=1;
      break;
   case 'z':
     print_mot_reg();
      break;
   case 't':
     {
     uint8_t tmp;
     tmp= get_mot_trq();
     printk("\n\r trq[%d] ",tmp);
     }
     break;
   case 'T':
     {
     int tmp;
     tmp= get_mot_trq();
     printk("\n\r==== input trq dec [%d]\n\r", tmp);
     scanf("%d",&tmp);
     set_mot_trq(tmp);
     }
     break;
   case 'i':
     {
     uint8_t tmp;
     tmp= get_mot_isgain();
     printk("\n\r isgain[%d] ",tmp);
     }
     break;
   case 'I':
     {
     int tmp;
     tmp= get_mot_isgain();
     printk("\n\r==== input isgain dec [%d]\n\r", tmp);
     scanf("%d",&tmp);
     set_mot_isgain(tmp);
     }
     break;

 
   }
  btst = get_conc_n();
  mot_rej=get_mot_rej();

  printk("\n\r nstep[%d] dir[%x] Mot_rej[%x] chk_conc[%x] conc=[%x]",nstep,dir,mot_rej,ena_check_conc,btst);
  set_dir_mot(dir);
 /// set_mot_rej(mot_rej);
  if(psk)
    {
    put_mot_nStep(nstep);
    psk=0;
    }

  }
}
}

///=============================================
////==============================================
void mot_spi_init(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
SPI_InitTypeDef  SPI_InitStructure;
  MOT_SPI_PeriphClockCmd(MOT_SPI_RCC, ENABLE);

RCC_AHB1PeriphClockCmd(MOT_SPI_SCK_PIN_RCC,ENABLE);
RCC_AHB1PeriphClockCmd(MOT_SPI_MISO_PIN_RCC,ENABLE);
RCC_AHB1PeriphClockCmd(MOT_SPI_MOSI_PIN_RCC,ENABLE);
////RCC_AHB1PeriphClockCmd(MOT_SPI_SCS_PIN_RCC,ENABLE);

GPIO_PinAFConfig(MOT_SPI_SCK_PIN_GPIO, MOT_SPI_SCK_PIN_NPIN, MOT_SPI_AF);
GPIO_PinAFConfig(MOT_SPI_MISO_PIN_GPIO, MOT_SPI_MISO_PIN_NPIN, MOT_SPI_AF);
GPIO_PinAFConfig(MOT_SPI_MOSI_PIN_GPIO, MOT_SPI_MOSI_PIN_NPIN, MOT_SPI_AF);
////GPIO_PinAFConfig(MOT_SPI_SCS_PIN_GPIO, MOT_SPI_SCS_PIN_NPIN, MOT_SPI_AF);

GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
////GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
///GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;
GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
GPIO_InitStructure.GPIO_Pin = MOT_SPI_MISO_PIN;
GPIO_Init(MOT_SPI_MISO_PIN_GPIO, &GPIO_InitStructure);

GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
GPIO_InitStructure.GPIO_Pin = MOT_SPI_SCK_PIN;
GPIO_Init(MOT_SPI_SCK_PIN_GPIO, &GPIO_InitStructure);
////GPIO_InitStructure.GPIO_Pin = MOT_SPI_MISO_PIN;
/////GPIO_Init(MOT_SPI_MISO_PIN_GPIO, &GPIO_InitStructure);
GPIO_InitStructure.GPIO_Pin = MOT_SPI_MOSI_PIN;
GPIO_Init(MOT_SPI_MOSI_PIN_GPIO, &GPIO_InitStructure);

////GPIO_InitStructure.GPIO_Pin = MOT_SPI_SCS_PIN;
/////GPIO_Init(MOT_SPI_SCS_PIN_GPIO, &GPIO_InitStructure);

SPI_I2S_DeInit(MOT_SPI);
SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
SPI_InitStructure.SPI_DataSize = SPI_DataSize_16b;
SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;///SPI_NSS_Hard;///SPI_NSS_Soft;///SPI_NSS_Hard;
SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_64;
SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
SPI_InitStructure.SPI_CRCPolynomial = 7;
SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
SPI_Init(MOT_SPI, &SPI_InitStructure);
SPI_Cmd(MOT_SPI, ENABLE);
}
uint16_t mot_spi_transfer(uint16_t i_data)
{
uint16_t rez=0;
GPIO_SetBits(MOT_SPI_SCS_PIN_GPIO, MOT_SPI_SCS_PIN);

while (SPI_I2S_GetFlagStatus(MOT_SPI, SPI_I2S_FLAG_TXE) == RESET);
SPI_I2S_SendData(MOT_SPI, i_data);
while (SPI_I2S_GetFlagStatus(MOT_SPI, SPI_I2S_FLAG_RXNE) == RESET);
while (SPI_I2S_GetFlagStatus(MOT_SPI, SPI_I2S_FLAG_TXE) == RESET);
rez=SPI_I2S_ReceiveData(MOT_SPI);
GPIO_ResetBits(MOT_SPI_SCS_PIN_GPIO, MOT_SPI_SCS_PIN);
return rez;
}
////==============================================
void mot_spi_set_br(uint16_t br)
{
uint16_t tmpreg = 0;
tmpreg = MOT_SPI->CR1& ~(0x7<<3);
tmpreg |=	br&(0x7<<3);
MOT_SPI->CR1=tmpreg;
}

void mot_spi_wr(uint8_t addr,uint16_t idata)
{
uint16_t tmp;
tmp=(addr&0x7)<<12;
tmp|= idata&0xfff;
mot_spi_transfer(tmp);
///printk("\n\r mot_spi_wr[%x:%x]",addr,idata);
}
void mot_spi_wrp(uint8_t addr,uint16_t *pdata)
{
uint16_t tmp;
memcpy(&tmp,pdata,sizeof(uint16_t));
mot_spi_wr(addr,tmp);
}
uint16_t mot_spi_rd(uint8_t addr)
{
uint16_t rez;
uint16_t tmp;
tmp=(addr&0x7)<<12;
tmp|= 0x8000;
rez=mot_spi_transfer(tmp);
return rez&0xfff;
}
////========================================================

CTRL_Register_t 	G_CTRL_REG;
TORQUE_Register_t 	G_TORQUE_REG;
 OFF_Register_t 	G_OFF_REG;
BLANK_Register_t	G_BLANK_REG;
DECAY_Register_t 	G_DECAY_REG;
STALL_Register_t 	G_STALL_REG;
DRIVE_Register_t 	G_DRIVE_REG;
STATUS_Register_t 	G_STATUS_REG;

void init_step_mot(void)
{
uint16_t tmp;
// CTRL Register

G_CTRL_REG.DTIME 	= 0;///0x03;
G_CTRL_REG.ISGAIN 	=0x3;/// 0;///0x03;
G_CTRL_REG.EXSTALL 	= 0x00;
G_CTRL_REG.MODE 	= 0x8;///0x03;
G_CTRL_REG.RSTEP 	= 0x00;
G_CTRL_REG.RDIR 	= 0x00;
G_CTRL_REG.ENBL 	= 0x01;

// TORQUE Register
G_TORQUE_REG.SIMPLTH = 0x00;
G_TORQUE_REG.TORQUE  = 0x8;///0xBA;

// OFF Register
G_OFF_REG.PWMMODE 	= 0x00;
G_OFF_REG.TOFF 		= 0x30;

// BLANK Register
G_BLANK_REG.ABT 	= 0x01;
G_BLANK_REG.TBLANK 	= 0x08;

// DECAY Register.
G_DECAY_REG.DECMOD  = 0x03;
G_DECAY_REG.TDECAY 	= 0x10;

// STALL Register
G_STALL_REG.VDIV 	= 0x03;
G_STALL_REG.SDCNT 	= 0x03;
G_STALL_REG.SDTHR 	= 0x40;

// DRIVE Register
G_DRIVE_REG.OCPTH 	= 0x01;
G_DRIVE_REG.IDRIVEP = 0x00;
G_DRIVE_REG.IDRIVEN = 0x00;
G_DRIVE_REG.TDRIVEP = 0x01;
G_DRIVE_REG.TDRIVEN = 0x01;
G_DRIVE_REG.OCPDEG 	= 0x01;

if(EE_Rd(ADDR_EEPROM_MOT_CTRL,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_CTRL_REG,sizeof(uint16_t)); ///error read
  }
mot_spi_wrp(ADDR_MOT_CTRL,(uint16_t*)&tmp);

if(EE_Rd(ADDR_EEPROM_MOT_TORQUE,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_TORQUE_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_TORQUE,(uint16_t*)&tmp);
printk("\n\r _TORQUE_ [%d]",tmp);

if(EE_Rd(ADDR_EEPROM_MOT_OFF,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_OFF_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_OFF,(uint16_t*)&tmp);

if(EE_Rd(ADDR_EEPROM_MOT_BLANK,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_BLANK_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_BLANK,(uint16_t*)&tmp);

if(EE_Rd(ADDR_EEPROM_MOT_DECAY,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_DECAY_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_DECAY,(uint16_t*)&tmp);

if(EE_Rd(ADDR_EEPROM_MOT_DECAY,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_STALL_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_STALL,(uint16_t*)&tmp);
if(EE_Rd(ADDR_EEPROM_MOT_DECAY,&tmp)!=0)
  {
  memcpy(&tmp,(uint16_t*)&G_DRIVE_REG,sizeof(uint16_t));
  }
mot_spi_wrp(ADDR_MOT_DRIVE,(uint16_t*)&tmp);
mot_spi_wr(ADDR_MOT_STATUS,0);

}
////========================================================
void set_mot_rej(uint8_t rej)
{
uint16_t tmp;
CTRL_Register_t *t_ctrl_reg=(CTRL_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_CTRL);

t_ctrl_reg->MODE=rej;
mot_spi_wr(ADDR_MOT_CTRL,tmp);

printk("\n\r set_mot_rej[%x]",rej);
EE_Wr(ADDR_EEPROM_MOT_CTRL,tmp);

tmp=mot_spi_rd(ADDR_MOT_CTRL);
}
uint8_t  get_mot_rej(void)
{
uint16_t tmp;
uint8_t rez;
CTRL_Register_t *t_ctrl_reg=(CTRL_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_CTRL);
rez=t_ctrl_reg->MODE;
return rez;
}

void set_mot_trq(uint8_t trq)
{
uint16_t tmp;
///uint16_t htmp;
TORQUE_Register_t *t_trq_reg=(TORQUE_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_TORQUE);

t_trq_reg->TORQUE=trq;
mot_spi_wr(ADDR_MOT_TORQUE,tmp);

tmp=mot_spi_rd(ADDR_MOT_TORQUE);
EE_Wr(ADDR_EEPROM_MOT_TORQUE,tmp);
printk("\n\r set_mot_trq[%x]",tmp);

}
uint8_t  get_mot_trq(void)
{
uint16_t tmp;
uint8_t rez;
TORQUE_Register_t *t_trq_reg=(TORQUE_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_TORQUE);
rez=t_trq_reg->TORQUE;
return rez;
}
uint8_t  get_mot_isgain(void)
{
uint16_t tmp;
uint8_t rez;
CTRL_Register_t *t_ctrl_reg=(CTRL_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_CTRL);
rez=t_ctrl_reg->ISGAIN;
return rez;
}
void set_mot_isgain(uint8_t rej)
{
uint16_t tmp;
CTRL_Register_t *t_ctrl_reg=(CTRL_Register_t*)&tmp;
tmp=mot_spi_rd(ADDR_MOT_CTRL);

t_ctrl_reg->ISGAIN=rej;
mot_spi_wr(ADDR_MOT_CTRL,tmp);

printk("\n\r set_ISGAIN[%x]",rej);

tmp=mot_spi_rd(ADDR_MOT_CTRL);
printk("\n\r MOT_CTRL[%x]",tmp);
EE_Wr(ADDR_EEPROM_MOT_CTRL,tmp);

}


void print_mot_reg(void)
{
uint16_t tmp;
tmp=mot_spi_rd(ADDR_MOT_CTRL);
printk("\n\r CTRL[%x]",tmp);

tmp=mot_spi_rd(ADDR_MOT_TORQUE);
printk("\n\r TORQUE[%x]",tmp);
tmp=mot_spi_rd(ADDR_MOT_OFF);
printk("\n\r OFF[%x]",tmp);
tmp=mot_spi_rd(ADDR_MOT_BLANK);
printk("\n\r BLANK[%x]",tmp);
tmp=mot_spi_rd(ADDR_MOT_STALL);
printk("\n\r STALL[%x]",tmp);
tmp=mot_spi_rd(ADDR_MOT_DRIVE);
printk("\n\r DRIVE[%x]",tmp);
tmp=mot_spi_rd(ADDR_MOT_STATUS);
printk("\n\r STATUS[%x]",tmp);

}
////extern CanRxMsg RxMessage;
void reset_mot_step(void)
{

}

static uint16_t mot_arr_from_per(uint16_t per)
{
  uint32_t arr = (uint32_t)per * 2U;

  if (arr < 2U) {
    arr = 2U;
  }
  if (arr > 65535U) {
    arr = 65535U;
  }
  return (uint16_t)arr;
}

/* Write the step period into the register the counter is using. A preloaded
   write stays in the shadow until the next update, so a short ramp finishes
   on the old fast period. Load the active register when the counter has not
   already passed the new ARR; otherwise park it in the preload. */
static void set_mot_per_hw(uint16_t per)
{
  uint16_t arr = mot_arr_from_per(per);
  uint16_t ccr = (uint16_t)(arr / 2U);

  if ((uint32_t)arr <= (uint32_t)MOT_STEP_TIM->CNT) {
    MOT_STEP_TIM->CR1 |= TIM_CR1_ARPE;
    MOT_STEP_TIM->CCMR1 |= TIM_CCMR1_OC1PE;
    MOT_STEP_TIM->ARR = arr;
    MOT_STEP_TIM->CCR1 = ccr;
    return;
  }
  MOT_STEP_TIM->CR1 &= (uint16_t)~TIM_CR1_ARPE;
  MOT_STEP_TIM->CCMR1 &= (uint16_t)~TIM_CCMR1_OC1PE;
  MOT_STEP_TIM->ARR = arr;
  MOT_STEP_TIM->CCR1 = ccr;
  MOT_STEP_TIM->CR1 |= TIM_CR1_ARPE;
  MOT_STEP_TIM->CCMR1 |= TIM_CCMR1_OC1PE;
  MOT_STEP_TIM->ARR = arr;
  MOT_STEP_TIM->CCR1 = ccr;
}

/* Timer is stopped. Put the slow period into both the active and preload
   registers, then drop the update flag that the forced reload raises. */
static void mot_prof_arm_timer(uint16_t per)
{
  TIM_Cmd(MOT_STEP_TIM, DISABLE);
  MOT_STEP_TIM->CNT = 0;
  set_mot_per_hw(per);
  MOT_STEP_TIM->EGR = TIM_EGR_UG;
  MOT_STEP_TIM->SR = 0;
}

static uint16_t mot_clamp_per(uint16_t per)
{
  if (per > MAX_PER) {
    return MAX_PER;
  }
  if (per < MIN_PER) {
    return MIN_PER;
  }
  return per;
}

/* Profile is built here from one full GO: cruise period + total steps.
   Time base matches the master (F_TIM / CAN_STEP_PER_PRESCALE). Accel matches
   DEFAULT_CNC3020: 500 mm/s^2, 400 steps/mm. The kinematic ramp at a fast feed
   is only a few tens of milliseconds, so the ramp is stretched to at least
   MOT_PROF_MIN_RAMP_MS and always starts from the slowest period the 16-bit
   timer can hold (ARR = per*2). */
#define MOT_PROF_F_TIM           60000000UL
#define MOT_PROF_PRESCALE        64UL
#define MOT_PROF_ACCEL_MM_S2     500UL
#define MOT_PROF_STEPS_PER_MM    400UL
#define MOT_PROF_MIN_RAMP_STEPS  64UL
#define MOT_PROF_MIN_RAMP_MS     300UL
#define MOT_PROF_SLOW_PER        32767UL

static struct {
  uint16_t cruise_per;
  uint16_t slow_per;
  uint16_t active_per;
  uint32_t accel_steps;
  uint32_t decel_steps;
  uint32_t total;
  uint32_t issued;
  uint32_t v_cruise;
  uint32_t v_slow;
} mot_prof;

static uint32_t mot_isqrt(uint32_t x)
{
  uint32_t op = x;
  uint32_t res = 0U;
  uint32_t one = 1UL << 30;

  while (one > op) {
    one >>= 2;
  }
  while (one != 0U) {
    if (op >= (res + one)) {
      op -= res + one;
      res = (res >> 1) + one;
    } else {
      res >>= 1;
    }
    one >>= 2;
  }
  return res;
}

static uint16_t mot_prof_per_from_rate(uint32_t v)
{
  uint32_t per;

  if (v == 0U) {
    return mot_prof.cruise_per;
  }
  per = (1UL << 20) / v;
  if (per > 65535U) {
    per = 65535U;
  }
  return mot_clamp_per((uint16_t)per);
}

/* ln(x) * 256 for x >= 2. */
static uint32_t mot_ln_q8(uint32_t x)
{
  uint32_t n = 0U;
  uint32_t frac;
  uint32_t sq;
  uint32_t ln;

  if (x < 2U) {
    return 0U;
  }
  while ((x >> n) >= 2U) {
    n++;
    if (n >= 31U) {
      break;
    }
  }
  if (n >= 8U) {
    frac = x >> (n - 8U);
  } else {
    frac = x << (8U - n);
  }
  if (frac < 256U) {
    frac = 256U;
  }
  frac -= 256U;
  if (frac > 255U) {
    frac = 255U;
  }
  sq = frac * frac;
  ln = frac - (sq / 512U) + ((sq / 256U) * frac) / 768U;
  ln += n * 177U;
  return ln;
}

/* Steps of a linear rate ramp that last about time_ms.
   N = T * (v_cruise - v_slow) / ln(v_cruise / v_slow). */
static uint32_t mot_ramp_steps_for_ms(uint16_t cruise, uint16_t slow, uint32_t time_ms)
{
  uint32_t rate_c;
  uint32_t rate_s;
  uint32_t ratio;
  uint32_t ln_q8;

  if (time_ms == 0U || slow <= cruise || cruise == 0U) {
    return 0U;
  }
  ratio = (uint32_t)slow / (uint32_t)cruise;
  if (ratio < 2U) {
    return 0U;
  }
  rate_c = MOT_PROF_F_TIM / ((uint32_t)cruise * MOT_PROF_PRESCALE);
  rate_s = MOT_PROF_F_TIM / ((uint32_t)slow * MOT_PROF_PRESCALE);
  if (rate_c <= (rate_s + 1U)) {
    return 0U;
  }
  ln_q8 = mot_ln_q8(ratio);
  if (ln_q8 == 0U) {
    return 0U;
  }
  return (uint32_t)(((uint64_t)time_ms * (uint64_t)(rate_c - rate_s) * 256ULL) /
                    ((uint64_t)ln_q8 * 1000ULL));
}

static void mot_prof_prepare(uint16_t cruise_per, uint32_t steps)
{
  uint16_t cruise;
  uint32_t slow;
  uint32_t rate;
  uint32_t kin;
  uint32_t ramp;
  uint32_t half;
  uint32_t timed;

  cruise = mot_clamp_per(cruise_per);
  rate = 0U;
  if (cruise != 0U) {
    rate = MOT_PROF_F_TIM / ((uint32_t)cruise * MOT_PROF_PRESCALE);
  }
  kin = 0U;
  if (rate > 0U) {
    kin = (rate * rate) / (2UL * MOT_PROF_ACCEL_MM_S2 * MOT_PROF_STEPS_PER_MM);
  }

  half = steps / 2U;
  ramp = 0U;
  if (steps >= 2U && half > 0U && kin > half) {
    /* Distance cannot reach the commanded feed. Triangle, lower peak. */
    uint32_t peak;

    ramp = half;
    peak = ((uint32_t)cruise * mot_isqrt(kin)) / mot_isqrt(half);
    if (peak < (uint32_t)cruise) {
      peak = cruise;
    }
    if (peak > 65535U) {
      peak = 65535U;
    }
    cruise = mot_clamp_per((uint16_t)peak);
  } else if (steps >= 2U) {
    ramp = kin;
  }

  slow = MOT_PROF_SLOW_PER;
  if (slow > (uint32_t)MAX_PER) {
    slow = (uint32_t)MAX_PER;
  }
  if (slow < (uint32_t)cruise) {
    slow = cruise;
  }

  if (steps >= 2U && half > 0U && slow > (uint32_t)cruise) {
    timed = mot_ramp_steps_for_ms(cruise, (uint16_t)slow, MOT_PROF_MIN_RAMP_MS);
    if (timed > ramp) {
      ramp = timed;
    }
    if (ramp < MOT_PROF_MIN_RAMP_STEPS) {
      ramp = MOT_PROF_MIN_RAMP_STEPS;
    }
    if (ramp > half) {
      ramp = half;
    }
  } else {
    ramp = 0U;
  }

  mot_prof.cruise_per = cruise;
  mot_prof.slow_per = (uint16_t)slow;
  mot_prof.accel_steps = ramp;
  mot_prof.decel_steps = ramp;
  mot_prof.total = steps;
  mot_prof.issued = 0U;
  mot_prof.v_cruise = (cruise == 0U) ? 0U : ((1UL << 20) / (uint32_t)cruise);
  mot_prof.v_slow = (slow == 0U) ? mot_prof.v_cruise : ((1UL << 20) / slow);
  mot_prof.active_per = (ramp == 0U) ? cruise : (uint16_t)slow;
  mot_prof_arm_timer(mot_prof.active_per);
}

static void mot_ramp_begin_chain(uint16_t target_per, uint32_t move_steps)
{
  mot_prof_prepare(target_per, move_steps);
}

static void mot_ramp_begin(uint16_t target_per, uint32_t move_steps)
{
  mot_prof_prepare(target_per, move_steps);
}

static void mot_ramp_on_step(void)
{
  uint32_t issued;
  uint32_t v;
  uint16_t per;

  mot_prof.issued++;
  issued = mot_prof.issued;
  if (mot_prof.accel_steps == 0U || mot_prof.v_cruise <= mot_prof.v_slow) {
    return;
  }
  if (issued < mot_prof.accel_steps) {
    v = mot_prof.v_slow +
        (uint32_t)(((uint64_t)(mot_prof.v_cruise - mot_prof.v_slow) * issued) /
                   mot_prof.accel_steps);
  } else if (issued >= (mot_prof.total - mot_prof.decel_steps)) {
    uint32_t into = issued - (mot_prof.total - mot_prof.decel_steps);

    if (into > mot_prof.decel_steps) {
      into = mot_prof.decel_steps;
    }
    v = mot_prof.v_cruise -
        (uint32_t)(((uint64_t)(mot_prof.v_cruise - mot_prof.v_slow) * into) /
                   mot_prof.decel_steps);
  } else {
    v = mot_prof.v_cruise;
  }
  if (v < mot_prof.v_slow) {
    v = mot_prof.v_slow;
  }
  per = mot_prof_per_from_rate(v);
  mot_prof.active_per = per;
  set_mot_per_hw(per);
}

static uint8_t mot_finish_stepping(void)
{
  if (mot_go_try_chain_isr() != 0U) {
    return 1U;
  }
  stop_mot_step_tim();
  can_go_step_done = 1U;
  return 0U;
}

void mot_go_start(uint8_t dirs, uint16_t per, uint32_t steps)
{
  if (steps == 0U) {
    put_mot_nStep(0U);
    return;
  }
  mot_ramp_begin(per, steps);
  printk("\n\rGo [dir=%x:per=%x:steps=%x] a=%x c=%x d=%x slow=%x ",
         dirs, per, (unsigned)steps,
         (unsigned)mot_prof.accel_steps,
         (unsigned)(steps - mot_prof.accel_steps - mot_prof.decel_steps),
         (unsigned)mot_prof.decel_steps,
         (unsigned)mot_prof.slow_per);
  set_dir_mot(dirs);
  ena_mot(1);
  num_Step = steps;
  TIM_ITConfig(MOT_STEP_TIM, TIM_IT_CC1, ENABLE);
  TIM_Cmd(MOT_STEP_TIM, ENABLE);
}

void mot_go_chain(uint8_t dirs, uint16_t per, uint32_t steps)
{
  if (steps == 0U) {
    return;
  }
  set_dir_mot(dirs);
  mot_ramp_begin_chain(per, steps);
  num_Step = steps;
  TIM_ITConfig(MOT_STEP_TIM, TIM_IT_CC1, ENABLE);
  TIM_Cmd(MOT_STEP_TIM, ENABLE);
}

void set_mot_per(uint16_t per)
{
  per = mot_clamp_per(per);
  mot_prof.accel_steps = 0U;
  mot_prof.decel_steps = 0U;
  mot_prof.active_per = per;
  mot_prof.cruise_per = per;
  set_mot_per_hw(per);
  printk("\n\r set_mot_per[%x]", per);
}

////=======================================================
static void stop_mot_step_tim(void)
{
TIM_Cmd(MOT_STEP_TIM, DISABLE);

}

void  set_dir_mot(uint8_t idat)
{
uint8_t tdat=idat&0x1;
cur_mot_dir= tdat;
#if 0
#if STEP_X
  tdat=idat&DIR_X;
#elif STEP_Y
  tdat=idat&DIR_Y;
#elif STEP_Z
  tdat=idat&DIR_Z;
#endif
#endif

if(tdat)
  {
  GPIO_SetBits(MOT_DIR_PIN_GPIO, MOT_DIR_PIN);
  }
else
  {
   GPIO_ResetBits(MOT_DIR_PIN_GPIO, MOT_DIR_PIN);
  }
}
void  set_reset_mot(uint8_t idat)
{
if(idat&0x1)
  {
  GPIO_SetBits(MOT_RESET_PIN_GPIO, MOT_RESET_PIN);
  }
else
  {
   GPIO_ResetBits(MOT_RESET_PIN_GPIO, MOT_RESET_PIN);
  }
}
void  set_step_mot(uint8_t idat)
{
if(idat&0x1)
  {
  GPIO_SetBits(MOT_STEP_PIN_GPIO, MOT_STEP_PIN);
  }
else
  {
   GPIO_ResetBits(MOT_STEP_PIN_GPIO, MOT_STEP_PIN);
  }
}

void  set_sleep_mot(uint8_t idat)
{
if(idat&0x1)
  {
  GPIO_SetBits(MOT_SLEEP_PIN_GPIO, MOT_SLEEP_PIN);
  }
else
  {
   GPIO_ResetBits(MOT_SLEEP_PIN_GPIO, MOT_SLEEP_PIN);
  }
}
///==================================================
void mot_step_tim_init(void)
{
NVIC_InitTypeDef NVIC_InitStructure;

RCC->APB2ENR |= MOT_STEP_TIM_RCC;
MOT_STEP_TIM ->PSC = DEF_MOT_TIM_PRESC;
MOT_STEP_TIM ->ARR = DEF_MOT_TIM_PERIOD;////
MOT_STEP_TIM ->CCR1 = DEF_MOT_TIM_PERIOD/2;////30;
TIM_ARRPreloadConfig(MOT_STEP_TIM, ENABLE);
TIM_OC1PreloadConfig(MOT_STEP_TIM, TIM_OCPreload_Enable);
MOT_STEP_TIM->CCER |= TIM_CCER_CC1E;////TIM_CCER_CC2NE;////| TIM_CCER_CC3NP;
MOT_STEP_TIM->BDTR |= TIM_BDTR_MOE;
MOT_STEP_TIM->CCMR1 = TIM_CCMR1_OC1M_0 | TIM_CCMR1_OC1M_1;
MOT_STEP_TIM->CR1 &= ~TIM_CR1_DIR;
MOT_STEP_TIM->CR1 &= ~TIM_CR1_CMS;

MOT_STEP_TIM ->DIER = TIM_DIER_CC1IE;
TIM_ClearITPendingBit(MOT_STEP_TIM, TIM_IT_CC1);

NVIC_InitStructure.NVIC_IRQChannel = MOT_TIM_IRQN;
//// highest priority
NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x00;

NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
//// highest priority
NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
NVIC_Init(&NVIC_InitStructure);

mot_prof.active_per = MAX_PER;
mot_prof.accel_steps = 0U;
mot_prof.decel_steps = 0U;
mot_prof.total = 0U;
mot_prof.issued = 0U;
}

///===========================================================
void ena_mot(uint8_t ena_dis)
{
uint16_t tmp;
////return ;
tmp=mot_spi_rd(ADDR_MOT_CTRL);
if(ena_dis&0x1)
{
tmp|=0x1;
}
else
{
tmp&= ~0x1;
}
mot_spi_wr(ADDR_MOT_CTRL,tmp);
}

void put_mot_nStep(uint32_t nstep)
{
  if(nstep){
     ena_mot(1) ;
     num_Step=nstep;
     TIM_ITConfig(MOT_STEP_TIM, TIM_IT_CC1, ENABLE);
     TIM_Cmd(MOT_STEP_TIM, ENABLE);
  }
  else{
  ///    ena_mot(0) ;
      num_Step=nstep;
      TIM_ITConfig(MOT_STEP_TIM, TIM_IT_CC1, DISABLE);
      TIM_Cmd(MOT_STEP_TIM, DISABLE);
  }
}

static uint8_t cur_step_out=0;
uint8_t use_enc=1;

int32_t step_coord=0;

void MOT_STEP_TIM_IRQHandler(void)
{
///uint8_t end_step=0;
uint8_t tconc;
tconc=  get_conc_n();
#if 0
if(ena_check_conc)
{
///tconc=  get_conc_n();
if(tconc & MASK_CON !=0x0)
  num_step=0;
}
#endif
if(cur_step_out)
  {
   cur_step_out=0;
   set_step_mot(cur_step_out);
  }
else
{
  ///=====check conc =========
  /* dir 0 stops on conc0, dir 1 on conc1. */
  if((cur_mot_dir&0x1)==0)
    {
      if((tconc & MASK_CON0) !=0x0)
           num_Step=0;
    }
  else
     {
     if((tconc & MASK_CON1) !=0x0)
           num_Step=0;
     }
  if(num_Step==0){
    mot_finish_stepping();
   }
  else{
   cur_step_out=1;
   set_step_mot(cur_step_out);
  if((cur_mot_dir&0x1)==0)
    step_coord++;
  else
    step_coord--;
  mot_ramp_on_step();
  if (use_enc && enc_seen) {
    /* Step until the encoder reaches the target set by the GO command. */
    if ((cur_mot_dir & 0x1) == 0) {
      if (curr_coord >= next_coord) {
        num_Step = 0;
      }
    } else if (curr_coord <= next_coord) {
      num_Step = 0;
    }
    if (num_Step > 1U) {
      num_Step--;
    } else if (num_Step != 0U) {
      num_Step = 1U;
    }
  } else {
    num_Step--;
  }
  if (num_Step == 0U) {
    mot_finish_stepping();
  }
  }
}
TIM_ClearITPendingBit(MOT_STEP_TIM, TIM_IT_CC1);
}

///=============================================
void motor_init(void)
{
///uint16_t tmp;
mot_step_tim_init();
mot_spi_init();

set_sleep_mot(1);
////set_ena_mot(1);
set_reset_mot(1);
uDelay(1000);
set_reset_mot(0);
uDelay(20000);
init_step_mot();
ena_mot(0) ;
/*
if(EE_ReadVariable(ADDR_EEPROM_MOT_REJ, &tmp)==0)
  {
    if(tmp>MAX_MOT_REJ)
      tmp=MAX_MOT_REJ;
   set_mot_rej(tmp);
  }
else
*/
 ///  set_mot_rej(DEF_MOT_REJ);

}
///==============================================
///spi_mot_cmd_t  req_spi_mot_cmd;

int wr_spi_mot(spi_mot_cmd_t *i_cmd)
{
mot_spi_wr(i_cmd->addr&0x7, i_cmd->w_val&0xffff);
///printk("\n\r wr_spi_mot[%x:%x:%x]",i_cmd->addr,i_cmd->len_dat,odat);

if(i_cmd->len_dat==4){
  mot_spi_wr((i_cmd->addr+1)&0x7, (i_cmd->w_val>>16)&0xffff);
///  printk("\n\r wr_spi_mot[%x:%x:%x]",i_cmd->addr+1,i_cmd->len_dat,odat);

}
return 0;
}

int rd_spi_mot(spi_mot_cmd_t *i_cmd)
{
uint32_t odat=0;
uint32_t odat1=0;

odat=mot_spi_rd(i_cmd->addr&0x7);
if(i_cmd->len_dat==4)
{
odat1= mot_spi_rd((i_cmd->addr+1)&0x7);
odat|= odat1<<16;
}
i_cmd->w_val=odat;
i_cmd->len_dat=5;    ///send all dat
printk("\n\r rd_spi_mot[%x:%x:%x]",i_cmd->addr,i_cmd->len_dat,odat);

 return 0;
}
