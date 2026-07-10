export interface Review {
  user: string
  text: string
  likes: number
}

export interface CommunityTip {
  id: number
  user: string
  title: string
  text: string
  likes: number
  tag: string
}

export interface Spot {
  name: string
  lng: number
  lat: number
  desc: string
  ticket: string
  rating: number
  likes: number
  category: string
  tags: string[]
  summary: string
  reviews: Review[]
}

export interface DayPlan {
  day: number
  color: string
  spots: Spot[]
}

export const itinerary: DayPlan[] = [
  {
    day: 1,
    color: '#FF4D4F',
    spots: [
      {
        name: '兵马俑',
        lng: 109.2835,
        lat: 34.3849,
        desc: '世界遗产 3h',
        ticket: '120元',
        rating: 4.9,
        likes: 3280,
        category: '历史遗迹',
        tags: ['打卡', '亲子', '必看'],
        summary: '游客最爱的一站，适合早晨前往避开人流。',
        reviews: [
          { user: '小雨', text: '现场很震撼，建议早点去。', likes: 96 },
          { user: '阿杰', text: '导览讲解很有意思，特别适合第一次来西安的人。', likes: 72 },
        ],
      },
      {
        name: '华清宫',
        lng: 109.2145,
        lat: 34.3723,
        desc: '唐代离宫 2h',
        ticket: '120元',
        rating: 4.7,
        likes: 2140,
        category: '古建筑',
        tags: ['浪漫', '夜景', '拍照'],
        summary: '适合感受唐风氛围，夜晚灯光很漂亮。',
        reviews: [
          { user: '晚风', text: '很适合情侣散步，夜景很美。', likes: 54 },
          { user: 'Mina', text: '园区比想象中大，建议留足时间。', likes: 41 },
        ],
      },
    ],
  },
  {
    day: 2,
    color: '#1890FF',
    spots: [
      {
        name: '陕历博',
        lng: 108.9617,
        lat: 34.2166,
        desc: '预约制 3h',
        ticket: '免费',
        rating: 4.6,
        likes: 1820,
        category: '博物馆',
        tags: ['免费', '室内', '文化'],
        summary: '馆藏丰富，适合想了解西安历史的人。',
        reviews: [
          { user: '文艺青年', text: '馆内展陈很细致，适合慢慢逛。', likes: 49 },
          { user: '旅行家', text: '预约后体验很好，尤其适合避暑。', likes: 37 },
        ],
      },
      {
        name: '大雁塔',
        lng: 108.9648,
        lat: 34.2185,
        desc: '1.5h',
        ticket: '40元',
        rating: 4.8,
        likes: 2630,
        category: '地标建筑',
        tags: ['地标', '拍照', '夜游'],
        summary: '西安地标之一，塔下吃喝逛很方便。',
        reviews: [
          { user: '小可', text: '晚上灯光很有氛围，适合散步。', likes: 83 },
          { user: '飞翔', text: '附近美食很多，逛完塔很适合吃小吃。', likes: 61 },
        ],
      },
      {
        name: '大唐不夜城',
        lng: 108.9662,
        lat: 34.2157,
        desc: '夜游',
        ticket: '免费',
        rating: 4.9,
        likes: 3150,
        category: '夜生活',
        tags: ['夜游', '美食', '热闹'],
        summary: '夜晚最具烟火气，适合收尾一天行程。',
        reviews: [
          { user: '琪琪', text: '很适合晚上去，灯光和氛围都很棒。', likes: 90 },
          { user: '老周', text: '路边小吃和表演都很有感觉。', likes: 71 },
        ],
      },
    ],
  },
]

export const defaultCenter: [number, number] = [108.94, 34.27]

export const communityTips: CommunityTip[] = [
  {
    id: 1,
    user: '小豆',
    title: '建议早点去兵马俑',
    text: '人真的很少，早上去体验会更好。',
    likes: 88,
    tag: '避峰',
  },
  {
    id: 2,
    user: '阿兰',
    title: '大唐不夜城很适合晚上',
    text: '灯光很美，逛完还能吃小吃。',
    likes: 72,
    tag: '夜游',
  },
]
