<script setup lang="ts">
import { computed, ref } from 'vue'
import { communityTips, type DayPlan, type Spot } from '../data/itinerary'

const props = defineProps<{
  itinerary: DayPlan[]
}>()

const emit = defineEmits<{
  (e: 'flyTo', spot: Spot): void
}>()

const query = ref('')

const dayLabel = (day: number) => `Day ${day}`

const flatSpots = computed(() =>
  props.itinerary.flatMap((dayPlan) =>
    dayPlan.spots.map((spot) => ({ ...spot, day: dayPlan.day, color: dayPlan.color })),
  ),
)

const filteredSpots = computed(() => {
  const q = query.value.trim().toLowerCase()
  if (!q) return flatSpots.value

  return flatSpots.value.filter((spot) => {
    const haystack = `${spot.name} ${spot.desc} ${spot.category} ${spot.tags.join(' ')} ${spot.summary}`.toLowerCase()
    return haystack.includes(q)
  })
})
</script>

<template>
  <aside class="sidebar">
    <div class="sidebar__header">
      <h1>西安 2 日游</h1>
      <p>搜索景点、筛选推荐，点击卡片即可定位地图。</p>
    </div>

    <label class="search-box">
      <span>🔎</span>
      <input v-model="query" placeholder="搜索兵马俑、夜景、免费、亲子..." />
    </label>

    <section class="hero-card">
      <h2>游客推荐</h2>
      <p>大家都在说：早上去兵马俑，晚上逛大唐不夜城，体验最完整。</p>
    </section>

    <section class="community-card">
      <div class="community-card__header">
        <h3>社区分享</h3>
        <span>评论区</span>
      </div>
      <div v-for="tip in communityTips" :key="tip.id" class="tip-item">
        <div class="tip-item__top">
          <strong>{{ tip.title }}</strong>
          <span class="tip-tag">{{ tip.tag }}</span>
        </div>
        <p>{{ tip.text }}</p>
        <small>{{ tip.user }} · 👍 {{ tip.likes }}</small>
      </div>
      <form class="tip-form" @submit.prevent>
        <input placeholder="写下你的旅行建议" />
        <button type="submit">提交</button>
      </form>
    </section>

    <div v-for="spot in filteredSpots" :key="spot.name" class="spot-card" @click="emit('flyTo', spot)">
      <div class="spot-card__top">
        <span class="spot-name">{{ spot.name }}</span>
        <span class="spot-ticket">{{ spot.ticket }}</span>
      </div>
      <div class="spot-meta">
        <span class="chip">⭐ {{ spot.rating }}</span>
        <span class="chip">👍 {{ spot.likes }}</span>
        <span class="chip">{{ spot.category }}</span>
      </div>
      <p>{{ spot.summary }}</p>
      <div class="tag-row">
        <span v-for="tag in spot.tags" :key="tag" class="tag">{{ tag }}</span>
      </div>
      <div class="review-strip">
        <span v-for="review in spot.reviews.slice(0, 2)" :key="review.user">“{{ review.text }}”</span>
      </div>
    </div>
  </aside>
</template>

<style scoped>
.sidebar {
  width: 320px;
  background: #fff;
  border-right: 1px solid #e6e8ef;
  padding: 20px;
  box-sizing: border-box;
  overflow-y: auto;
}

.sidebar__header h1 {
  margin: 0 0 8px;
  font-size: 22px;
  color: #1f2937;
}

.sidebar__header p {
  margin: 0 0 16px;
  color: #6b7280;
  font-size: 14px;
  line-height: 1.5;
}

.search-box {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 10px 12px;
  margin-bottom: 14px;
  border: 1px solid #e5e7eb;
  border-radius: 999px;
  background: #f9fafb;
}

.search-box input {
  border: none;
  outline: none;
  width: 100%;
  background: transparent;
}

.hero-card {
  border-radius: 14px;
  padding: 12px 14px;
  margin-bottom: 14px;
  background: linear-gradient(135deg, #eff6ff, #fef3c7);
}

.hero-card h2 {
  margin: 0 0 6px;
  font-size: 16px;
  color: #111827;
}

.hero-card p {
  margin: 0;
  color: #4b5563;
  font-size: 13px;
  line-height: 1.5;
}

.spot-card {
  width: 100%;
  border: 1px solid #e5e7eb;
  border-radius: 12px;
  padding: 12px 14px;
  margin-bottom: 10px;
  background: #f9fafb;
  text-align: left;
  cursor: pointer;
  transition: transform 0.15s ease, box-shadow 0.15s ease;
}

.spot-card:hover {
  transform: translateY(-1px);
  box-shadow: 0 6px 16px rgba(15, 23, 42, 0.08);
}

.spot-card__top {
  display: flex;
  justify-content: space-between;
  gap: 8px;
  margin-bottom: 6px;
}

.spot-name {
  font-weight: 700;
  color: #111827;
}

.spot-ticket {
  color: #2563eb;
  font-size: 13px;
  white-space: nowrap;
}

.spot-meta {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
  margin-bottom: 6px;
}

.chip,
.tag {
  display: inline-flex;
  align-items: center;
  padding: 3px 8px;
  border-radius: 999px;
  background: #e0f2fe;
  color: #0369a1;
  font-size: 12px;
}

.tag {
  background: #fef3c7;
  color: #92400e;
}

.spot-card p {
  margin: 0 0 6px;
  color: #6b7280;
  font-size: 13px;
  line-height: 1.45;
}

.tag-row {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
  margin-bottom: 8px;
}

.review-strip {
  display: flex;
  flex-direction: column;
  gap: 4px;
  color: #4b5563;
  font-size: 12px;
}

.community-card {
  border: 1px solid #e5e7eb;
  border-radius: 14px;
  padding: 12px;
  margin-bottom: 14px;
  background: #fcfdff;
}

.community-card__header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 10px;
}

.community-card__header h3 {
  margin: 0;
  font-size: 15px;
  color: #111827;
}

.community-card__header span {
  font-size: 12px;
  color: #2563eb;
}

.tip-item {
  padding: 8px 0;
  border-bottom: 1px dashed #e5e7eb;
}

.tip-item:last-child {
  border-bottom: none;
}

.tip-item__top {
  display: flex;
  justify-content: space-between;
  gap: 8px;
  margin-bottom: 4px;
}

.tip-item p {
  margin: 0 0 4px;
  font-size: 13px;
  color: #4b5563;
}

.tip-item small {
  color: #6b7280;
}

.tip-tag {
  font-size: 11px;
  padding: 2px 6px;
  border-radius: 999px;
  background: #fef3c7;
  color: #92400e;
}

.tip-form {
  display: flex;
  gap: 8px;
  margin-top: 10px;
}

.tip-form input {
  flex: 1;
  border: 1px solid #d1d5db;
  border-radius: 8px;
  padding: 8px 10px;
  outline: none;
}

.tip-form button {
  border: none;
  border-radius: 8px;
  padding: 8px 10px;
  background: #2563eb;
  color: white;
  cursor: pointer;
}
</style>
