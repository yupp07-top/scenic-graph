<script setup lang="ts">
import { ref } from 'vue'
import Sidebar from './components/Sidebar.vue'
import MapContainer from './components/MapContainer.vue'
import { itinerary, type Spot } from './data/itinerary'

const selectedSpot = ref<Spot | null>(null)

const handleFlyTo = (spot: Spot) => {
  selectedSpot.value = spot
}
</script>

<template>
  <div class="app-shell">
    <Sidebar :itinerary="itinerary" @fly-to="handleFlyTo" />
    <div class="main-panel">
      <header class="topbar">
        <div>
          <p class="eyebrow">西安旅行社区</p>
          <h2>游客攻略 · 点评 · 推荐</h2>
        </div>
        <span class="topbar-badge">实时更新</span>
      </header>
      <MapContainer :itinerary="itinerary" :selected-spot="selectedSpot" />
    </div>
  </div>
</template>

<style scoped>
.app-shell {
  display: flex;
  min-height: 100vh;
  background: #f3f4f6;
}

.main-panel {
  flex: 1;
  display: flex;
  flex-direction: column;
}

.topbar {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 14px 18px;
  background: rgba(255, 255, 255, 0.92);
  border-bottom: 1px solid #e5e7eb;
}

.eyebrow {
  margin: 0 0 2px;
  font-size: 12px;
  color: #2563eb;
  text-transform: uppercase;
  letter-spacing: 0.12em;
}

.topbar h2 {
  margin: 0;
  font-size: 18px;
  color: #111827;
}

.topbar-badge {
  padding: 6px 10px;
  border-radius: 999px;
  background: #dcfce7;
  color: #166534;
  font-size: 12px;
}
</style>
