<script setup lang="ts">
import { onBeforeUnmount, onMounted, ref, watch } from 'vue'
import { defaultCenter, type DayPlan, type Spot } from '../data/itinerary'

declare global {
  interface Window {
    AMap: any
    AMapLoader?: {
      load: (options: { key: string; version: string; securityJsCode?: string; plugins: string[] }) => Promise<void>
    }
    _AMapSecurityConfig?: {
      securityJsCode?: string
    }
  }
}

const props = defineProps<{
  itinerary: DayPlan[]
  selectedSpot: Spot | null
}>()

const mapContainer = ref<HTMLDivElement | null>(null)
const map = ref<any>(null)
const infoWindow = ref<any>(null)
const markers = ref<any[]>([])
const polylines = ref<any[]>([])

const loadAMap = () => {
  return new Promise<void>((resolve, reject) => {
    if (window.AMap) {
      resolve()
      return
    }

    const key = import.meta.env.VITE_AMAP_KEY
    const securityJsCode = import.meta.env.VITE_AMAP_SECURITY_JS_CODE

    if (!key) {
      reject(new Error('Missing VITE_AMAP_KEY'))
      return
    }

    const script = document.createElement('script')
    script.src = `https://webapi.amap.com/loader.js?key=${key}&plugin=AMap.Scale,AMap.ToolBar,AMap.Driving&v=2.0&securityJsCode=${securityJsCode || ''}`
    script.async = true
    script.onload = () => {
      window.AMapLoader?.load?.({
        key,
        version: '2.0',
        securityJsCode,
        plugins: ['AMap.Scale', 'AMap.ToolBar', 'AMap.Driving'],
      }).then(() => resolve()).catch(reject)
    }
    script.onerror = () => reject(new Error('Failed to load AMap SDK'))
    document.head.appendChild(script)
  })
}

const renderMap = async () => {
  if (!mapContainer.value) return

  try {
    await loadAMap()

    if (!mapContainer.value) return

    map.value = new window.AMap.Map(mapContainer.value, {
      center: defaultCenter,
      zoom: 11,
      viewMode: '3D',
      pitch: 45,
      resizeEnable: true,
    })

    infoWindow.value = new window.AMap.InfoWindow({ autoMove: true })
    drawItinerary()
  } catch (error) {
    console.error('AMap load failed', error)
  }
}

const clearMapObjects = () => {
  markers.value.forEach((marker) => marker.setMap(null))
  polylines.value.forEach((polyline) => polyline.setMap(null))
  markers.value = []
  polylines.value = []
  if (infoWindow.value) {
    infoWindow.value.close()
  }
}

const findSpotMeta = (spot: Spot) => {
  for (const dayPlan of props.itinerary) {
    const index = dayPlan.spots.findIndex((item) => item.name === spot.name)
    if (index >= 0) {
      return { day: dayPlan.day, index: index + 1 }
    }
  }
  return { day: 1, index: 1 }
}

const drawItinerary = () => {
  if (!map.value) return

  clearMapObjects()

  props.itinerary.forEach((dayPlan) => {
    const linePath = dayPlan.spots.map((spot) => [spot.lng, spot.lat])
    const polyline = new window.AMap.Polyline({
      path: linePath,
      strokeColor: dayPlan.color,
      strokeWeight: 3,
      strokeOpacity: 0.9,
      strokeStyle: 'dashed',
      lineJoin: 'round',
      lineCap: 'round',
      zIndex: 1,
    })
    polyline.setMap(map.value)
    polylines.value.push(polyline)

    dayPlan.spots.forEach((spot, index) => {
      const marker = new window.AMap.Marker({
        position: [spot.lng, spot.lat],
        map: map.value,
        title: spot.name,
        label: { content: `${index + 1}`, direction: 'right' },
      })

      marker.on('click', () => openInfoWindow(spot, dayPlan.day, index + 1))
      markers.value.push(marker)
    })
  })
}

const openInfoWindow = (spot: Spot, day: number, index: number) => {
  if (!map.value || !infoWindow.value) return
  const content = `
    <div style="min-width:240px;line-height:1.5">
      <strong>${spot.name}</strong><br/>
      第 ${day} 天第 ${index} 站<br/>
      <span>门票：${spot.ticket}</span><br/>
      <span>游玩时长：${spot.desc}</span><br/>
      <span>评分：${spot.rating} · 👍 ${spot.likes}</span><br/>
      <span>推荐语：${spot.summary}</span>
    </div>
  `

  infoWindow.value.open(map.value, [spot.lng, spot.lat])
  infoWindow.value.setContent(content)
}

const flyToSpot = (spot: Spot) => {
  if (!map.value) return
  const meta = findSpotMeta(spot)
  map.value.setCenter([spot.lng, spot.lat])
  map.value.setZoom(14)
  openInfoWindow(spot, meta.day, meta.index)
}

watch(
  () => props.itinerary,
  () => {
    drawItinerary()
  },
  { deep: true },
)

watch(
  () => props.selectedSpot,
  (spot) => {
    if (spot) {
      flyToSpot(spot)
    }
  },
  { deep: true },
)

onMounted(() => {
  renderMap()
})

onBeforeUnmount(() => {
  clearMapObjects()
  if (map.value) {
    map.value.destroy()
    map.value = null
  }
})
</script>

<template>
  <div class="map-shell">
    <div ref="mapContainer" class="map-container"></div>
  </div>
</template>

<style scoped>
.map-shell {
  flex: 1;
  min-height: 100vh;
}

.map-container {
  width: 100%;
  height: 100vh;
}
</style>
