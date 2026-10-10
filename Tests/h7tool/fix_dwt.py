from pathlib import Path
p=Path('STM32H743XIH6/Board/System/bsp_dwt.c')
s=p.read_bytes().decode('latin1')
marker='uint32_t DWT_GetTick(void)'
helper='''/* Debug probe disconnect may clear TRCENA while firmware still uses DWT. */
static void DWT_EnsureRunning(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();
}

'''
s=s.replace(marker,helper+marker)
s=s.replace('    return DWT->CYCCNT;','    DWT_EnsureRunning();\n    return DWT->CYCCNT;')
a=s.index('    /*',s.index('void DWT_DelayUs'))
b=s.index('\n}',a)
s=s[:a]+'''    if ((s_DWT_InitFlag == 0U) || (us == 0U) || (us > DWT_MAX_DELAY_US))
    {
        return;
    }

    DWT_EnsureRunning();
    startTick = DWT->CYCCNT;
    targetTick = us * DWT_TICK_PER_US;
    startHalTick = HAL_GetTick();
    deltaHalTick = us / 1000 + 1;

    /* Unsigned elapsed cycles remain valid across CYCCNT wrap. */
    while ((uint32_t)(DWT->CYCCNT - startTick) < targetTick)
    {
        /* Also recover if a probe disconnects after entering this delay. */
        if ((CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk) == 0U ||
            (DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U)
        {
            DWT_EnsureRunning();
        }
        if (Timer_GetDiffMs(startHalTick) > deltaHalTick) break;
    }'''+s[b:]
a=s.index('    /*',s.index('void DWT_DelayNs'));b=s.index('\n}',a)
s=s[:a]+'''    if ((s_DWT_InitFlag == 0U) || (ns == 0U) || (ns > DWT_MAX_DELAY_NS))
    {
        return;
    }

    DWT_EnsureRunning();
    startTick = DWT->CYCCNT;
    targetTick = (uint32_t)(((uint64_t)ns * DWT_CPU_FREQ_MHZ + 999U) / 1000U);
    while ((uint32_t)(DWT->CYCCNT - startTick) < targetTick)
    {
        if ((CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk) == 0U ||
            (DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U)
        {
            DWT_EnsureRunning();
        }
    }'''+s[b:]
s=s.replace('(DWT_MAX_DELAY_US - startTick + 1U) + endTick','(0xFFFFFFFFU - startTick + 1U) + endTick')
p.write_bytes(s.replace('\r\n','\n').replace('\n','\r\n').encode('latin1'))
