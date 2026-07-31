# 남대현 — SDN / 5G·6G 네트워크 연구 포트폴리오

국립부경대학교 정보통신공학전공, ION Lab (지도교수: 이재욱)에서 수행한 SDN 기반 5G/6G 코어-전송망 통합 및 지능형 경로 제어 연구 4편을 정리한 저장소입니다.

## 논문 목록 (연구 진행 순서)

| # | 논문 | 학회/대회 | 저자 순서 | 폴더 |
|---|------|-----------|-----------|------|
| 1 | Implementation of a Converged Transport and Core Network Testbed for 6G | ICOIN 2026 | 2저자 | [`01-icoin-converged-transport-core-testbed`](./01-icoin-converged-transport-core-testbed) |
| 2 | SDN 기반 전송망 통합을 위한 6G 모바일 네트워크 구조 설계 및 구현 | 학부논문경진대회 (동계) | 1저자 | [`02-6g-sdn-transport-core-integration`](./02-6g-sdn-transport-core-integration) |
| 3 | SDN 기반 백홀 네트워크에서의 서비스 인지형 동적 경로 제어 구현 | 학부논문경진대회 (하계) / KICS | 1저자 | [`03-service-aware-dynamic-path-control`](./03-service-aware-dynamic-path-control) |
| 4 | SDN 기반 스마트 팩토리 네트워크에서 LLM 자연어 인터페이스를 활용한 무중단 경로 제어 구현 | 2026 대한임베디드공학회 ICT 대학생 논문경진대회 | 1저자 | [`04-llm-smart-factory-seamless-path-control`](./04-llm-smart-factory-seamless-path-control) |

## 연구 흐름

1편 → 2편 → 3편 → 4편 순서로 하나의 연구 줄기가 이어집니다.

1. **[ICOIN]** 접근망-전송망-코어망을 3개 VM으로 명확히 분리하고, 모든 트래픽이 전송망을 강제로 경유하도록(enforced path) 설계한 6G 전송-코어 통합 테스트베드를 국제학회에서 검증
2. **[동계]** 이 구조를 5개 VM으로 확장해 5G 코어(Open5GS)와 SDN 전송망(ONOS/Mininet)을 GTP 터널링 기반으로 통합하는 테스트베드로 발전시킴
3. **[하계]** 같은 테스트베드에서 서비스 유형(포트 기반)을 인지해 VIP 트래픽에 우선 경로를 할당하고, Make-Before-Break 방식으로 무중단 경로 전환을 구현
4. **[ICT]** 경로 제어에 LLM(Llama 3.1 8B, Groq API)을 자연어 인터페이스로 결합, 비전문 사용자도 자연어 명령으로 스마트 팩토리 네트워크 경로를 제어할 수 있도록 확장

## 폴더 구조

각 논문 폴더는 아래와 같이 구성됩니다.

```
0X-paper-name/
├── paper/       # 논문 원문 PDF
├── figures/     # 논문에서 추출한 그림/스크린샷
├── code/        # 구현 코드 (추가 예정)
└── README.md    # 논문 요약, 저자, 핵심 결과
```

> `code/` 폴더는 현재 논문 PDF만 반영된 상태이며, 실제 구현 코드(Open5GS/UERANSIM/ONOS/Mininet 설정, LLM 에이전트 스크립트 등)는 추후 추가 예정입니다.

## 공통 기술 스택

Open5GS, UERANSIM, ONOS, Mininet, OpenFlow, GTP 터널링, tcpdump/BPF, Groq API (Llama 3.1 8B), Python

## 지원

이 연구는 2025년도 정부(과학기술정보통신부) 재원으로 한국연구재단의 지원을 받아 수행되었습니다. (No. RS-2025-00558169)
ICOIN 논문은 정보통신기획평가원(IITP) 지원도 함께 받았습니다. (No. RS-2023-00225468)
